#include "./main.hpp"
#include <stdexcept>
#include <algorithm>
#include <numeric>

CartItemCollection::CartItemCollection() = default;

void CartItemCollection::Add(const std::string& productId, int quantity) {
    auto it = items.find(productId);
    if (it != items.end()) {
        it->second.Quantity += quantity;
    } else {
        items.emplace(productId, CartItem(productId, quantity));
    }
}

void CartItemCollection::Update(const std::string& productId, int quantity) {
    if (quantity <= 0) {
        Remove(productId);
    } else {
        items[productId] = CartItem(productId, quantity);
    }
}

void CartItemCollection::Remove(const std::string& productId) {
    items.erase(productId);
}

std::vector<CartItem> CartItemCollection::GetAll() const {
    std::vector<CartItem> allItems;
    allItems.reserve(items.size());
    for (const auto& itemPair : items) {
        allItems.push_back(itemPair.second);
    }
    return allItems;
}


void DiscountCalculator:: ApplyDiscountCode(const std::string& code)
{
    if (discountCodePool.find(code) != discountCodePool.end()) {
        discountCode = code;
    } else {
        throw std::invalid_argument("Invalid discount code");
    }
};
double DiscountCalculator::CalculateDiscount(double subtotal) const
{
    if (discountCode.empty()) return 0;
    auto rate = discountCodePool.find(discountCode) != discountCodePool.end() ? discountCodePool.at(discountCode) : 0;
    return subtotal * rate;
};
// TODO: Extract a DiscountCalculator class with:
//       - the collection of Discount Rates
//       - ApplyDiscountCode
//       - CalculateDiscount

ShoppingCart::ShoppingCart(const Customer& customer)
    : items(), customer(customer),  discountCalculator() {}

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

double ShoppingCart::CalculateSubtotal(const std::vector<Product>& products) const {
    double total = 0.0;
    auto allItems = items.GetAll();
    for (const auto& item : allItems) {
        auto product = std::find_if(products.begin(), products.end(),
                                    [&item](const Product& p) { return p.Id == item.ProductId; });
        if (product != products.end()) {
            double price = product->Price;
            switch (customer.priceLevel) {
                case PriceLevel::Premium:
                    price *= 0.9; // 10% off
                    break;
                case PriceLevel::VIP:
                    price *= 0.85; // 15% off
                    break;
                default:
                    break;
            }
            total += price * item.Quantity;
        }
    }
    return total;
}

double ShoppingCart::CalculateTax(double subtotal) const {
    return subtotal * TAX_RATE;
}

// TODO: Extract applyDiscountCode and calculateDiscount into the new DiscountCalculator class
void ShoppingCart::ApplyDiscountCode(const std::string& code)
{
    discountCalculator.ApplyDiscountCode(code);
}

double ShoppingCart::CalculateDiscount(double subtotal) const
{
    return discountCalculator.CalculateDiscount(subtotal);
}


double ShoppingCart::CalculateShippingCost(const std::vector<Product>& products) const {
    double subtotal = CalculateSubtotal(products);
    
    auto allItems = items.GetAll();
    double totalWeight = std::accumulate(allItems.begin(), allItems.end(), 0.0,
                                         [&products](double sum, const CartItem& item){
                                             auto product = std::find_if(products.begin(), products.end(),
                                                                         [&item](const Product& p) { return p.Id == item.ProductId; });
                                             return product != products.end() ? sum + product->Weight * item.Quantity : sum;
                                         });

    double shippingCost = 5 + (totalWeight * 0.1);

    if (customer.priceLevel == PriceLevel::VIP || subtotal > 100) {
        return 0;
    }

    return shippingCost;
}

int ShoppingCart::CalculateLoyaltyPoints(const std::vector<Product>& products) const {
    int points = 0;
    double subtotal = CalculateSubtotal(products);
    
    points += static_cast<int>(subtotal / 10);

    auto allItems = items.GetAll();
    for (const auto& entry : allItems) {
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