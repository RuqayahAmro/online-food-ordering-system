#include <algorithm>
#include <cctype>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

#include "Burger.h"
#include "CardPayment.h"
#include "CashPayment.h"
#include "CheeseDecorator.h"
#include "CustomerObserver.h"
#include "DrinkDecorator.h"
#include "KitchenObserver.h"
#include "Order.h"
#include "Pizza.h"
#include "SauceDecorator.h"
#include "WalletPayment.h"

namespace {

constexpr unsigned short kPort = 8080;
constexpr std::size_t kMaxRequestBytes = 1024 * 1024;

#ifdef _WIN32
using Socket = SOCKET;
constexpr Socket kInvalidSocket = INVALID_SOCKET;
void closeSocket(Socket socket) { closesocket(socket); }
#else
using Socket = int;
constexpr Socket kInvalidSocket = -1;
void closeSocket(Socket socket) { close(socket); }
#endif

class SocketHandle {
public:
    explicit SocketHandle(Socket socket) : socket_(socket) {}
    ~SocketHandle() {
        if (socket_ != kInvalidSocket) {
            closeSocket(socket_);
        }
    }
    SocketHandle(const SocketHandle&) = delete;
    SocketHandle& operator=(const SocketHandle&) = delete;
    Socket get() const { return socket_; }

private:
    Socket socket_;
};

struct HttpRequest {
    std::string method;
    std::string path;
    std::string body;
};

struct HttpResponse {
    int status;
    std::string contentType;
    std::string body;
};

struct WebOrder {
    std::unique_ptr<Order> order;
    std::shared_ptr<CustomerObserver> customerObserver;
    std::shared_ptr<KitchenObserver> kitchenObserver;
};

std::map<int, WebOrder> orders;
int nextOrderId = 1;
std::string webRoot;

std::string joinPath(const std::string& base, const std::string& name) {
    if (base.empty()) {
        return name;
    }
#ifdef _WIN32
    return base + "\\" + name;
#else
    return base + "/" + name;
#endif
}

std::string jsonEscape(const std::string& value) {
    std::ostringstream result;
    for (const unsigned char ch : value) {
        switch (ch) {
        case '"': result << "\\\""; break;
        case '\\': result << "\\\\"; break;
        case '\b': result << "\\b"; break;
        case '\f': result << "\\f"; break;
        case '\n': result << "\\n"; break;
        case '\r': result << "\\r"; break;
        case '\t': result << "\\t"; break;
        default:
            if (ch < 0x20) {
                result << "\\u" << std::hex << std::setw(4) << std::setfill('0')
                       << static_cast<int>(ch) << std::dec;
            } else {
                result << static_cast<char>(ch);
            }
        }
    }
    return result.str();
}

std::string jsonString(const std::string& value) {
    return "\"" + jsonEscape(value) + "\"";
}

class JsonObjectParser {
public:
    explicit JsonObjectParser(const std::string& input) : input_(input), position_(0) {}

    std::map<std::string, std::string> parse() {
        std::map<std::string, std::string> result;
        skipWhitespace();
        expect('{');
        skipWhitespace();
        if (consume('}')) {
            return result;
        }
        while (true) {
            const std::string key = parseString();
            skipWhitespace();
            expect(':');
            skipWhitespace();
            const std::string value = input_[position_] == '"'
                                          ? parseString()
                                          : parseScalar();
            result[key] = value;
            skipWhitespace();
            if (consume('}')) {
                break;
            }
            expect(',');
            skipWhitespace();
        }
        skipWhitespace();
        if (position_ != input_.size()) {
            throw std::invalid_argument("Unexpected content after JSON object.");
        }
        return result;
    }

private:
    std::string parseString() {
        expect('"');
        std::string value;
        while (position_ < input_.size()) {
            const char ch = input_[position_++];
            if (ch == '"') {
                return value;
            }
            if (ch != '\\') {
                value += ch;
                continue;
            }
            if (position_ == input_.size()) {
                break;
            }
            const char escaped = input_[position_++];
            switch (escaped) {
            case '"': value += '"'; break;
            case '\\': value += '\\'; break;
            case '/': value += '/'; break;
            case 'b': value += '\b'; break;
            case 'f': value += '\f'; break;
            case 'n': value += '\n'; break;
            case 'r': value += '\r'; break;
            case 't': value += '\t'; break;
            case 'u':
            {
                unsigned int codePoint = parseHexCodeUnit();
                if (codePoint >= 0xd800 && codePoint <= 0xdbff) {
                    if (input_.compare(position_, 2, "\\u") != 0) {
                        throw std::invalid_argument("Invalid Unicode surrogate pair in JSON.");
                    }
                    position_ += 2;
                    const unsigned int low = parseHexCodeUnit();
                    if (low < 0xdc00 || low > 0xdfff) {
                        throw std::invalid_argument("Invalid Unicode surrogate pair in JSON.");
                    }
                    codePoint = 0x10000 + ((codePoint - 0xd800) << 10) + (low - 0xdc00);
                } else if (codePoint >= 0xdc00 && codePoint <= 0xdfff) {
                    throw std::invalid_argument("Invalid Unicode surrogate pair in JSON.");
                }
                appendUtf8(value, codePoint);
                break;
            }
            default:
                throw std::invalid_argument("Invalid escape in JSON string.");
            }
        }
        throw std::invalid_argument("Unterminated JSON string.");
    }

    unsigned int parseHexCodeUnit() {
        if (position_ + 4 > input_.size()) {
            throw std::invalid_argument("Incomplete Unicode escape in JSON.");
        }
        unsigned int result = 0;
        for (int index = 0; index < 4; ++index) {
            const char ch = input_[position_++];
            result <<= 4;
            if (ch >= '0' && ch <= '9') result += static_cast<unsigned int>(ch - '0');
            else if (ch >= 'a' && ch <= 'f') result += static_cast<unsigned int>(ch - 'a' + 10);
            else if (ch >= 'A' && ch <= 'F') result += static_cast<unsigned int>(ch - 'A' + 10);
            else throw std::invalid_argument("Invalid Unicode escape in JSON.");
        }
        return result;
    }

    static void appendUtf8(std::string& output, unsigned int codePoint) {
        if (codePoint <= 0x7f) {
            output += static_cast<char>(codePoint);
        } else if (codePoint <= 0x7ff) {
            output += static_cast<char>(0xc0 | (codePoint >> 6));
            output += static_cast<char>(0x80 | (codePoint & 0x3f));
        } else if (codePoint <= 0xffff) {
            output += static_cast<char>(0xe0 | (codePoint >> 12));
            output += static_cast<char>(0x80 | ((codePoint >> 6) & 0x3f));
            output += static_cast<char>(0x80 | (codePoint & 0x3f));
        } else {
            output += static_cast<char>(0xf0 | (codePoint >> 18));
            output += static_cast<char>(0x80 | ((codePoint >> 12) & 0x3f));
            output += static_cast<char>(0x80 | ((codePoint >> 6) & 0x3f));
            output += static_cast<char>(0x80 | (codePoint & 0x3f));
        }
    }

    std::string parseScalar() {
        const std::size_t start = position_;
        while (position_ < input_.size() && input_[position_] != ',' &&
               input_[position_] != '}' &&
               !std::isspace(static_cast<unsigned char>(input_[position_]))) {
            ++position_;
        }
        if (start == position_) {
            throw std::invalid_argument("Missing JSON value.");
        }
        return input_.substr(start, position_ - start);
    }

    void skipWhitespace() {
        while (position_ < input_.size() &&
               std::isspace(static_cast<unsigned char>(input_[position_]))) {
            ++position_;
        }
    }

    bool consume(char expected) {
        if (position_ < input_.size() && input_[position_] == expected) {
            ++position_;
            return true;
        }
        return false;
    }

    void expect(char expected) {
        if (!consume(expected)) {
            throw std::invalid_argument("Malformed JSON request.");
        }
    }

    const std::string& input_;
    std::size_t position_;
};

std::string field(const std::map<std::string, std::string>& values,
                  const std::string& name, const std::string& fallback = "") {
    const auto found = values.find(name);
    return found == values.end() ? fallback : found->second;
}

bool booleanField(const std::map<std::string, std::string>& values,
                  const std::string& name) {
    const std::string value = field(values, name, "false");
    if (value == "true") {
        return true;
    }
    if (value == "false") {
        return false;
    }
    throw std::invalid_argument("Invalid boolean value for " + name + ".");
}

std::string numberJson(double value) {
    std::ostringstream result;
    result << std::fixed << std::setprecision(2) << value;
    return result.str();
}

std::string orderJson(const Order& order) {
    const std::vector<PriceLine> lines = order.getMeal().getPriceBreakdown();
    std::ostringstream result;
    result << "{\"id\":" << order.getId()
           << ",\"meal\":" << jsonString(order.getMeal().getDescription())
           << ",\"items\":[";
    for (std::size_t index = 0; index < lines.size(); ++index) {
        if (index != 0) {
            result << ',';
        }
        result << "{\"name\":" << jsonString(lines[index].item)
               << ",\"price\":" << numberJson(lines[index].price) << '}';
    }
    result << "],\"total\":" << numberJson(order.getTotalPrice())
           << ",\"paymentMethod\":" << jsonString(order.getPaymentMethodName())
           << ",\"paid\":" << (order.isPaid() ? "true" : "false")
           << ",\"paymentMessage\":" << jsonString(order.getLastPaymentMessage())
           << ",\"status\":" << jsonString(order.getStatus())
           << ",\"nextStep\":" << jsonString(order.getNextStep()) << '}';
    return result.str();
}

HttpResponse jsonResponse(int status, const std::string& body) {
    return {status, "application/json; charset=utf-8", body};
}

HttpResponse errorResponse(int status, const std::string& message) {
    return jsonResponse(status, "{\"error\":" + jsonString(message) + "}");
}

std::unique_ptr<Meal> createMeal(const std::string& mealName,
                                 const std::map<std::string, std::string>& values) {
    std::unique_ptr<Meal> meal;
    if (mealName == "burger") {
        meal = std::make_unique<Burger>();
    } else if (mealName == "pizza") {
        meal = std::make_unique<Pizza>();
    } else {
        throw std::invalid_argument("Choose a valid meal.");
    }

    if (booleanField(values, "cheese")) {
        meal = std::make_unique<CheeseDecorator>(std::move(meal));
    }
    if (booleanField(values, "sauce")) {
        meal = std::make_unique<SauceDecorator>(std::move(meal));
    }
    if (booleanField(values, "drink")) {
        meal = std::make_unique<DrinkDecorator>(std::move(meal));
    }
    return meal;
}

void setPayment(Order& order, const std::map<std::string, std::string>& values) {
    const std::string method = field(values, "payment");
    if (method == "cash") {
        order.setPaymentStrategy(std::make_unique<CashPayment>());
    } else if (method == "card") {
        order.setPaymentStrategy(std::make_unique<CardPayment>(field(values, "cardNumber")));
    } else if (method == "wallet") {
        const std::string balanceText = field(values, "walletBalance");
        if (balanceText.empty()) {
            throw std::invalid_argument("Enter your wallet balance.");
        }
        std::size_t parsed = 0;
        const double balance = std::stod(balanceText, &parsed);
        if (parsed != balanceText.size() || !std::isfinite(balance)) {
            throw std::invalid_argument("Enter a valid wallet balance.");
        }
        order.setPaymentStrategy(
            std::make_unique<WalletPayment>(field(values, "walletId"), balance));
    } else {
        throw std::invalid_argument("Choose a valid payment method.");
    }
}

HttpResponse createOrder(const std::string& body) {
    const auto values = JsonObjectParser(body).parse();
    const std::string customerName = field(values, "customerName");
    if (customerName.empty()) {
        throw std::invalid_argument("Enter your name.");
    }
    if (customerName.size() > 80) {
        throw std::invalid_argument("Name must be 80 characters or fewer.");
    }

    WebOrder entry;
    entry.order = std::make_unique<Order>(
        nextOrderId, createMeal(field(values, "meal"), values));
    entry.customerObserver = std::make_shared<CustomerObserver>(customerName, std::cout);
    entry.kitchenObserver = std::make_shared<KitchenObserver>(std::cout);
    entry.order->attach(entry.customerObserver);
    entry.order->attach(entry.kitchenObserver);
    setPayment(*entry.order, values);
    const PaymentResult paymentResult = entry.order->processPayment();
    if (!paymentResult.success) {
        throw std::invalid_argument(paymentResult.message);
    }
    const int id = nextOrderId++;
    const std::string response = orderJson(*entry.order);
    orders.emplace(id, std::move(entry));
    return jsonResponse(201, response);
}

HttpResponse listOrders() {
    std::ostringstream result;
    result << '[';
    bool first = true;
    for (const auto& entry : orders) {
        if (!first) {
            result << ',';
        }
        first = false;
        result << orderJson(*entry.second.order);
    }
    result << ']';
    return jsonResponse(200, result.str());
}

HttpResponse advanceOrder(const std::string& path) {
    const std::string prefix = "/api/orders/";
    const std::string suffix = "/advance";
    const std::string idText = path.substr(prefix.size(),
                                           path.size() - prefix.size() - suffix.size());
    std::size_t parsed = 0;
    const int id = std::stoi(idText, &parsed);
    if (parsed != idText.size()) {
        throw std::invalid_argument("Invalid order ID.");
    }
    const auto found = orders.find(id);
    if (found == orders.end()) {
        return errorResponse(404, "Order not found.");
    }
    Order& order = *found->second.order;
    if (!order.isPaid()) {
        return errorResponse(409, "Complete payment before advancing this order.");
    }
    const std::string status = order.getStatus();
    if (status == "Placed") {
        order.startPreparing();
    } else if (status == "Preparing") {
        order.dispatch();
    } else if (status == "Out for Delivery") {
        order.deliver();
    } else {
        return errorResponse(409, "This order has already been delivered.");
    }
    return jsonResponse(200, orderJson(order));
}

std::string lower(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    return value;
}

HttpRequest readRequest(Socket socket) {
    std::string data;
    char buffer[4096];
    std::size_t headerEnd = std::string::npos;
    std::size_t contentLength = 0;
    bool haveContentLength = false;

    while ((headerEnd = data.find("\r\n\r\n")) == std::string::npos) {
        const int received = recv(socket, buffer, sizeof(buffer), 0);
        if (received <= 0) {
            throw std::runtime_error("Connection closed before HTTP headers were received.");
        }
        data.append(buffer, static_cast<std::size_t>(received));
        if (data.size() > kMaxRequestBytes) {
            throw std::invalid_argument("HTTP request is too large.");
        }
    }

    const std::string headers = data.substr(0, headerEnd);
    std::istringstream headerStream(headers);
    HttpRequest request{};
    std::string version;
    headerStream >> request.method >> request.path >> version;
    if (request.method.empty() || request.path.empty() || version.rfind("HTTP/", 0) != 0) {
        throw std::invalid_argument("Malformed HTTP request line.");
    }
    std::string line;
    std::getline(headerStream, line);
    while (std::getline(headerStream, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        const std::size_t colon = line.find(':');
        if (colon == std::string::npos) {
            continue;
        }
        const std::string name = lower(line.substr(0, colon));
        const std::string value = line.substr(colon + 1);
        if (name == "content-length") {
            try {
                contentLength = static_cast<std::size_t>(std::stoul(value));
                haveContentLength = true;
            } catch (const std::exception&) {
                throw std::invalid_argument("Invalid Content-Length header.");
            }
        }
    }
    if (contentLength > kMaxRequestBytes) {
        throw std::invalid_argument("HTTP request is too large.");
    }
    if (contentLength != 0 && !haveContentLength) {
        throw std::invalid_argument("Missing Content-Length header.");
    }
    const std::size_t bodyStart = headerEnd + 4;
    while (data.size() - bodyStart < contentLength) {
        const int received = recv(socket, buffer, sizeof(buffer), 0);
        if (received <= 0) {
            throw std::runtime_error("Connection closed before the request body was received.");
        }
        data.append(buffer, static_cast<std::size_t>(received));
        if (data.size() > kMaxRequestBytes + bodyStart) {
            throw std::invalid_argument("HTTP request is too large.");
        }
    }
    request.body = data.substr(bodyStart, contentLength);
    const std::size_t query = request.path.find('?');
    if (query != std::string::npos) {
        request.path.erase(query);
    }
    return request;
}

std::string readFile(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        throw std::runtime_error("Unable to read web asset: " + path);
    }
    std::ostringstream contents;
    contents << file.rdbuf();
    return contents.str();
}

HttpResponse handleRequest(const HttpRequest& request) {
    try {
        if (request.method == "GET" && request.path == "/api/menu") {
            std::ostringstream menu;
            menu << "{\"meals\":[{\"id\":\"burger\",\"name\":\"Classic Burger\","
                 << "\"price\":" << numberJson(Burger::kBasePrice)
                 << "},{\"id\":\"pizza\",\"name\":\"Margherita Pizza\","
                 << "\"price\":" << numberJson(Pizza::kBasePrice)
                 << "}],\"extras\":[{\"id\":\"cheese\",\"name\":\"Extra Cheese\","
                 << "\"price\":" << numberJson(CheeseDecorator::kPrice)
                 << "},{\"id\":\"sauce\",\"name\":\"Extra Sauce\","
                 << "\"price\":" << numberJson(SauceDecorator::kPrice)
                 << "},{\"id\":\"drink\",\"name\":\"Drink\","
                 << "\"price\":" << numberJson(DrinkDecorator::kPrice) << "}]}";
            return jsonResponse(200, menu.str());
        }
        if (request.method == "GET" && request.path == "/api/orders") {
            return listOrders();
        }
        if (request.method == "POST" && request.path == "/api/orders") {
            return createOrder(request.body);
        }
        if (request.method == "POST" && request.path.rfind("/api/orders/", 0) == 0 &&
            request.path.size() > 15 &&
            request.path.compare(request.path.size() - 8, 8, "/advance") == 0) {
            return advanceOrder(request.path);
        }
        if (request.method == "GET") {
            std::string asset;
            std::string contentType;
            if (request.path == "/" || request.path == "/index.html") {
                asset = "index.html";
                contentType = "text/html; charset=utf-8";
            } else if (request.path == "/styles.css") {
                asset = "styles.css";
                contentType = "text/css; charset=utf-8";
            } else if (request.path == "/app.js") {
                asset = "app.js";
                contentType = "text/javascript; charset=utf-8";
            } else {
                return errorResponse(404, "Not found.");
            }
            return {200, contentType, readFile(joinPath(webRoot, asset))};
        }
        return errorResponse(405, "Method not allowed.");
    } catch (const std::invalid_argument& error) {
        return errorResponse(400, error.what());
    } catch (const std::logic_error& error) {
        return errorResponse(409, error.what());
    } catch (const std::exception& error) {
        std::cerr << "Request failed: " << error.what() << '\n';
        return errorResponse(500, "The server could not process the request.");
    }
}

void sendResponse(Socket socket, const HttpResponse& response) {
    std::string statusText = "OK";
    if (response.status == 201) statusText = "Created";
    else if (response.status == 400) statusText = "Bad Request";
    else if (response.status == 404) statusText = "Not Found";
    else if (response.status == 405) statusText = "Method Not Allowed";
    else if (response.status == 409) statusText = "Conflict";
    else if (response.status == 500) statusText = "Internal Server Error";

    std::ostringstream header;
    header << "HTTP/1.1 " << response.status << ' ' << statusText << "\r\n"
           << "Content-Type: " << response.contentType << "\r\n"
           << "Content-Length: " << response.body.size() << "\r\n"
           << "Cache-Control: no-store\r\n"
           << "X-Content-Type-Options: nosniff\r\n"
           << "Connection: close\r\n\r\n";
    const std::string bytes = header.str() + response.body;
    std::size_t sent = 0;
    while (sent < bytes.size()) {
        const int result = send(socket, bytes.data() + sent,
                                static_cast<int>(bytes.size() - sent), 0);
        if (result <= 0) {
            return;
        }
        sent += static_cast<std::size_t>(result);
    }
}

void serveClient(Socket socket) {
    SocketHandle client(socket);
    try {
        const HttpRequest request = readRequest(socket);
        sendResponse(socket, handleRequest(request));
    } catch (const std::exception& error) {
        std::cerr << "HTTP request error: " << error.what() << '\n';
        sendResponse(socket, errorResponse(400, error.what()));
    }
}

}  // namespace

int main(int, char* argv[]) {
#ifdef _WIN32
    WSADATA data;
    if (WSAStartup(MAKEWORD(2, 2), &data) != 0) {
        std::cerr << "Unable to initialize Windows networking.\n";
        return 1;
    }
#endif
    try {
        const std::string executablePath = argv[0];
        const std::size_t separator = executablePath.find_last_of("\\/");
        const std::string executableDirectory =
            separator == std::string::npos ? "" : executablePath.substr(0, separator);
        webRoot = joinPath(executableDirectory, "web");
        std::ifstream indexFile(joinPath(webRoot, "index.html"), std::ios::binary);
        if (!indexFile) {
            throw std::runtime_error("Web files not found at " + webRoot +
                                     ". Rebuild the project to copy the web assets.");
        }
        SocketHandle server(socket(AF_INET, SOCK_STREAM, IPPROTO_TCP));
        if (server.get() == kInvalidSocket) {
            throw std::runtime_error("Unable to create the local web server socket.");
        }
        int reuseAddress = 1;
        setsockopt(server.get(), SOL_SOCKET, SO_REUSEADDR,
                   reinterpret_cast<const char*>(&reuseAddress), sizeof(reuseAddress));
        sockaddr_in address{};
        address.sin_family = AF_INET;
        address.sin_port = htons(kPort);
        inet_pton(AF_INET, "127.0.0.1", &address.sin_addr);
        if (bind(server.get(), reinterpret_cast<sockaddr*>(&address), sizeof(address)) != 0) {
            throw std::runtime_error("Could not listen on 127.0.0.1:8080. Is the port already in use?");
        }
        if (listen(server.get(), SOMAXCONN) != 0) {
            throw std::runtime_error("Unable to start listening for browser connections.");
        }
        std::cout << "Food Ordering browser UI: http://127.0.0.1:" << kPort
                  << "\nKeep this window open while using the UI. Press Ctrl+C to stop.\n";
        while (true) {
            const Socket client = accept(server.get(), nullptr, nullptr);
            if (client == kInvalidSocket) {
                throw std::runtime_error("Unable to accept a browser connection.");
            }
            serveClient(client);
        }
    } catch (const std::exception& error) {
        std::cerr << "FoodOrderingWebServer: " << error.what() << '\n';
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }
}
