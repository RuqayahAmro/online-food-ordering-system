const form = document.querySelector("#order-form");
const paymentSelect = document.querySelector("#payment");
const summaryItems = document.querySelector("#summary-items");
const totalElement = document.querySelector("#summary-total");
const resultElement = document.querySelector("#order-result");
const mealCards = [...document.querySelectorAll(".meal-card")];
const extras = [...document.querySelectorAll("[data-extra-price]")];

let menu = null;
let selectedMeal = "burger";
let currentOrder = null;

const money = (value) => `$${Number(value).toFixed(2)}`;

async function request(path, options = {}) {
  const response = await fetch(path, {
    ...options,
    headers: { "Content-Type": "application/json", ...options.headers },
  });
  const payload = await response.json();
  if (!response.ok) {
    throw new Error(payload.error || "The request could not be completed.");
  }
  return payload;
}

function updateSummary() {
  if (!menu) return;
  const meal = menu.meals.find((item) => item.id === selectedMeal);
  const selectedExtras = extras.filter((input) => input.checked);
  const total = meal.price + selectedExtras.reduce((sum, input) => sum + Number(input.dataset.extraPrice), 0);

  summaryItems.innerHTML = "";
  const addLine = (label, price, base = false) => {
    const line = document.createElement("div");
    line.className = `summary-line${base ? " base" : ""}`;
    const name = document.createElement("span");
    const amount = document.createElement("span");
    name.textContent = label;
    amount.textContent = money(price);
    line.append(name, amount);
    summaryItems.append(line);
  };
  addLine(meal.name, meal.price, true);
  selectedExtras.forEach((input) => {
    const extra = menu.extras.find((item) => item.id === input.name);
    addLine(extra.name, extra.price);
  });
  totalElement.textContent = money(total);
}

function renderOrder(order) {
  currentOrder = order;
  resultElement.innerHTML = "";
  const card = document.createElement("section");
  card.className = "order-card";
  const heading = document.createElement("h3");
  heading.textContent = order.paid ? "Order confirmed!" : "Order created";
  const detail = document.createElement("p");
  detail.textContent = `Order #${order.id} · ${order.meal}`;
  const payment = document.createElement("p");
  payment.textContent = order.paymentMessage;
  const status = document.createElement("div");
  status.className = "order-meta";
  status.innerHTML = `<span>Kitchen status</span><strong></strong>`;
  status.querySelector("strong").textContent = order.status;
  const next = document.createElement("div");
  next.className = "order-meta";
  next.innerHTML = `<span>Next step</span><strong></strong>`;
  next.querySelector("strong").textContent = order.nextStep;
  card.append(heading, detail, payment, status, next);
  if (order.paid && order.status !== "Delivered") {
    const advance = document.createElement("button");
    advance.className = "advance-order";
    advance.type = "button";
    advance.textContent = `Update status: ${order.nextStep} →`;
    advance.addEventListener("click", async () => {
      advance.disabled = true;
      try {
        renderOrder(await request(`/api/orders/${order.id}/advance`, { method: "POST", body: "{}" }));
      } catch (error) {
        showError(error.message);
      }
    });
    card.append(advance);
  } else if (order.status === "Delivered") {
    const done = document.createElement("p");
    done.textContent = "Delivered. Enjoy your meal!";
    card.append(done);
  }
  resultElement.append(card);
}

function showError(message) {
  resultElement.innerHTML = "";
  const error = document.createElement("p");
  error.className = "error-message";
  error.textContent = message;
  resultElement.append(error);
}

function togglePaymentFields() {
  document.querySelector("#card-details").hidden = paymentSelect.value !== "card";
  document.querySelector("#wallet-details").hidden = paymentSelect.value !== "wallet";
}

mealCards.forEach((button) => {
  button.addEventListener("click", () => {
    selectedMeal = button.dataset.meal;
    mealCards.forEach((card) => {
      const selected = card === button;
      card.classList.toggle("selected", selected);
      card.setAttribute("aria-pressed", String(selected));
    });
    updateSummary();
  });
});

extras.forEach((input) => input.addEventListener("change", updateSummary));
paymentSelect.addEventListener("change", togglePaymentFields);

form.addEventListener("submit", async (event) => {
  event.preventDefault();
  const submit = form.querySelector(".place-order");
  const submitLabel = submit.querySelector("span");
  submit.disabled = true;
  submitLabel.textContent = "Placing order...";
  resultElement.innerHTML = "";
  try {
    const values = new FormData(form);
    const cardNumber = values.get("cardNumber").trim();
    if (values.get("payment") === "card" && !/^\d{16}$/.test(cardNumber.replace(/ /g, ""))) {
      throw new Error("Enter exactly 16 digits for the simulated card payment.");
    }
    const payload = {
      customerName: values.get("customerName").trim(),
      meal: selectedMeal,
      cheese: document.querySelector('input[name="cheese"]').checked,
      sauce: document.querySelector('input[name="sauce"]').checked,
      drink: document.querySelector('input[name="drink"]').checked,
      payment: values.get("payment"),
      cardNumber,
      walletId: values.get("walletId").trim(),
      walletBalance: values.get("walletBalance"),
    };
    renderOrder(await request("/api/orders", { method: "POST", body: JSON.stringify(payload) }));
  } catch (error) {
    showError(error.message);
  } finally {
    submit.disabled = false;
    submitLabel.textContent = "Place my order";
  }
});

async function start() {
  try {
    menu = await request("/api/menu");
    menu.meals.forEach((meal) => {
      document.querySelector(`[data-price="${meal.id}"]`).textContent = money(meal.price);
    });
    extras.forEach((input) => {
      const extra = menu.extras.find((item) => item.id === input.name);
      input.dataset.extraPrice = extra.price;
      input.closest(".extra-row").querySelector(".extra-price").textContent = `+${money(extra.price)}`;
    });
    updateSummary();
  } catch (error) {
    showError(`Could not connect to the local C++ server. ${error.message}`);
  }
  togglePaymentFields();
}

start();
