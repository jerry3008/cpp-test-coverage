#include "./main.hpp"
#include <stdexcept>
#include <algorithm>
#include <numeric>

ShoppingCart::ShoppingCart(const Customer& customer)
    : items(), customer(customer), discountCode("") {}



// TODO: Update the following methods to move CartItem management details to the CartItemCollection
//       - AddItem
//       - RemoveItem
//       - UpdateQuantity
void CartItemCollection::Add(const std::string& productId, int quantity)
{
    if(items.find(productId) == items.end())
    {
        items[productId]= CartItem(productId, quantity);
    }else {
         items[productId].Quantity += quantity;
    }
    
    
};

void CartItemCollection::Remove(const std::string& productId)
{
    items.erase(productId);
}


void CartItemCollection::Update(const std::string& productId, int quantity)
{
    if(quantity <= 0)
    {
        Remove(productId);
    }else{
        items[productId] = CartItem(productId, quantity);
    }
}

std::vector<CartItem>CartItemCollection::GetAll() const
 {
    std::vector<CartItem> result;
    for(const auto& item: items)
    {
        result.push_back(item.second);
    }
    return result;
 };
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
    items.Update(productId, quantity);
}

// TODO: For the following methods that are concerned with Items
//       instead, call items.GetAll() and update the iteration logic

double ShoppingCart::CalculateSubtotal(const std::vector<Product>& products) const {
    double subtotal = 0;
    auto r = items.GetAll();
    for (const auto& entry : r) {
        auto product = std::find_if(products.begin(), products.end(),
                                    [&entry](const Product& p) { return p.Id == entry.ProductId; });
        if (product != products.end()) {
            double price = product->Price;
            if (customer.priceLevel == PriceLevel::Premium) {
                price *= 0.9;  // 10% off for premium customers
            } else if (customer.priceLevel == PriceLevel::VIP) {
                price *= 0.85;  // 15% off for VIP customers
            }
            subtotal += price * entry.Quantity;
        }
    }
    return subtotal;
}

double ShoppingCart::CalculateTax(double subtotal) const {
    return subtotal * taxRate;
}

void ShoppingCart::ApplyDiscountCode(const std::string& code) {
    const std::vector<std::string> validCodes = {"SAVE10", "SUMMER20", "VIP15"};
    if (std::find(validCodes.begin(), validCodes.end(), code) != validCodes.end()) {
        discountCode = code;
    } else {
        throw std::invalid_argument("Invalid discount code");
    }
}

double ShoppingCart::CalculateDiscount(double subtotal) const {
    if (discountCode == "SAVE10") {
        return subtotal * 0.1;
    } else if (discountCode == "SUMMER20") {
        return subtotal * 0.2;
    } else if (discountCode == "VIP15") {
        return subtotal * 0.15;
    } else {
        return 0;
    }
}

double ShoppingCart::CalculateShippingCost(const std::vector<Product>& products) const {
    double totalWeight = 0;
    auto r = items.GetAll();
    for (const auto& entry : r) {
        auto product = std::find_if(products.begin(), products.end(),
                                    [&entry](const Product& p) { return p.Id == entry.ProductId; });
        if (product != products.end()) {
            totalWeight += product->Weight * entry.Quantity;
        }
    }

    double shippingCost = 5 + (totalWeight * 0.1);

    if (customer.priceLevel == PriceLevel::VIP || CalculateSubtotal(products) > 100) {
        return 0;
    }

    return shippingCost;
}

int ShoppingCart::CalculateLoyaltyPoints(const std::vector<Product>& products) const {
    int points = 0;
    auto r = items.GetAll();
    double subtotal = CalculateSubtotal(products);

    points += static_cast<int>(subtotal / 10);

    for (const auto& entry : r) {
        auto product = std::find_if(products.begin(), products.end(),
                                    [&entry](const Product& p) { return p.Id == entry.ProductId; });
        if (product != products.end() && product->Category == "electronics") {
            points += entry.Quantity * 5;
        }
    }

    if (customer.priceLevel == PriceLevel::VIP) {
        points *= 2;
    }

    return points;
}

OrderSummary ShoppingCart::GetOrderSummary(const std::vector<Product>& products) const {
    double subtotal = CalculateSubtotal(products);
    double tax = CalculateTax(subtotal);
    double discount = CalculateDiscount(subtotal);
    double shippingCost = CalculateShippingCost(products);
    double total = subtotal + tax - discount + shippingCost;
    int loyaltyPoints = CalculateLoyaltyPoints(products);

    return {subtotal, tax, discount, shippingCost, total, loyaltyPoints};
}