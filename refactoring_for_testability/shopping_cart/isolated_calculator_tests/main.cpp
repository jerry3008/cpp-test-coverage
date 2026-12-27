#include "./main.hpp"
#include <stdexcept>
#include <algorithm>
#include <numeric>

void CartItemCollection::Add(const std::string& productId, int quantity) {
    if (items.find(productId) != items.end()) {
        items[productId].Quantity += quantity;
    } else {
        items[productId] = CartItem{productId, quantity};
    }
}

void CartItemCollection::Update(const std::string& productId, int quantity) {
    if (quantity <= 0) {
        Remove(productId);
    } else {
        items[productId] = CartItem{productId, quantity};
    }
}

void CartItemCollection::Remove(const std::string& productId) {
    items.erase(productId);
}

void CartItemCollection::Clear() {
    items.clear();
}

std::vector<CartItem> CartItemCollection::GetAll() const {
    std::vector<CartItem> allItems;
    allItems.reserve(items.size());
    for (const auto& itemPair : items) {
        allItems.push_back(itemPair.second);
    }
    return allItems;
}

PriceCalculator::PriceCalculator(const Customer& customer, const CartItemCollection& items)
    : customer(customer), items(items) {}

double PriceCalculator::CalculateItemPrice(const Product& product) const {
    double price = product.Price;
    if (customer.CustomerPriceLevel == PriceLevel::Premium) {
        price *= 0.9;
    } else if (customer.CustomerPriceLevel == PriceLevel::VIP) {
        price *= 0.85;
    }
    return price;
}

double PriceCalculator::CalculateSubtotal(const std::vector<Product>& products) const {
    double total = 0.0;
    auto cartItems = items.GetAll();
    
    for (const auto& item : cartItems) {
        for (const auto& product : products) {
            if (product.Id == item.ProductId) {
                total += CalculateItemPrice(product) * item.Quantity;
                break;
            }
        }
    }
    
    return total;
}

double PriceCalculator::CalculateTax(double subtotal) const {
    return subtotal * 0.1;
}

DiscountCalculator::DiscountCalculator() = default;

void DiscountCalculator::ApplyDiscountCode(const std::string& code) {
    if (DISCOUNT_RATES.find(code) == DISCOUNT_RATES.end()) {
        throw std::invalid_argument("Invalid discount code");
    }
    discountCode = code;
}

double DiscountCalculator::CalculateDiscount(double subtotal) const {
    if (discountCode.empty()) return 0;
    auto it = DISCOUNT_RATES.find(discountCode);
    if (it != DISCOUNT_RATES.end()) {
        return subtotal * it->second;
    }
    return 0;
}

ShippingCalculator::ShippingCalculator(const Customer& customer, const CartItemCollection& items)
    : customer(customer), items(items) {}

double ShippingCalculator::Calculate(const std::vector<Product>& products, double subtotal) const {
    if (customer.CustomerPriceLevel == PriceLevel::VIP || subtotal > 100) {
        return 0;
    }

    double totalWeight = 0.0;
    auto cartItems = items.GetAll();
    
    for (const auto& item : cartItems) {
        for (const auto& product : products) {
            if (product.Id == item.ProductId) {
                totalWeight += product.Weight * item.Quantity;
                break;
            }
        }
    }

    return BASE_RATE + (totalWeight * WEIGHT_RATE);
}

LoyaltyPointsCalculator::LoyaltyPointsCalculator(const Customer& customer, const CartItemCollection& items)
    : customer(customer), items(items) {}

int LoyaltyPointsCalculator::Calculate(const std::vector<Product>& products, double subtotal) const {
    int points = static_cast<int>(subtotal / 10);
    auto cartItems = items.GetAll();

    for (const auto& entry : cartItems) {
        for (const auto& product : products) {
            if (product.Id == entry.ProductId && product.Category == "electronics") {
                points += entry.Quantity * 5;
                break;
            }
        }
    }

    if (customer.CustomerPriceLevel == PriceLevel::VIP) {
        points *= 2;
    }

    return points;
}

ShoppingCart::ShoppingCart(const Customer& cust)
    : items(), customer(cust), priceCalculator(customer, items), discountCalculator(),
      shippingCalculator(customer, items), loyaltyPointsCalculator(customer, items) {}

void ShoppingCart::AddItem(const Product& product, int quantity) {
    if (!product.InStock) {
        throw std::invalid_argument("Product out of stock");
    }
    items.Add(product.Id, quantity);
}

void ShoppingCart::RemoveItem(const std::string& productId) {
    items.Remove(productId);
}

void ShoppingCart::UpdateQuantity(const std::string& productId, int quantity) {
    if (quantity <= 0) {
        RemoveItem(productId);
    } else {
        items.Update(productId, quantity);
    }
}

void ShoppingCart::ApplyDiscountCode(const std::string& code) {
    discountCalculator.ApplyDiscountCode(code);
}

double ShoppingCart::CalculateShippingCost(const std::vector<Product>& products) const {
    double subtotal = priceCalculator.CalculateSubtotal(products);
    return shippingCalculator.Calculate(products, subtotal);
}

int ShoppingCart::CalculateLoyaltyPoints(const std::vector<Product>& products) const {
    double subtotal = priceCalculator.CalculateSubtotal(products);
    return loyaltyPointsCalculator.Calculate(products, subtotal);
}

OrderSummary ShoppingCart::GetOrderSummary(const std::vector<Product>& products) const {
    double subtotal = priceCalculator.CalculateSubtotal(products);
    double tax = priceCalculator.CalculateTax(subtotal);
    double discount = discountCalculator.CalculateDiscount(subtotal);
    double shippingCost = CalculateShippingCost(products);
    double total = subtotal + tax - discount + shippingCost;
    int loyaltyPoints = CalculateLoyaltyPoints(products);

    return {subtotal, tax, discount, shippingCost, total, loyaltyPoints};
}