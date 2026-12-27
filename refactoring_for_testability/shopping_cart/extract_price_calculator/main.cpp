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

double PriceCalculator :: CalculateSubtotal(const std::vector<Product>& products) const
{
    double total = 0.0;
    auto allItems = items.GetAll();
    for (const auto& item : allItems) {
        auto product = std::find_if(products.begin(), products.end(),
                                    [&item](const Product& p) { return p.Id == item.ProductId; });
        if (product != products.end()) 
        {
            total += CalculateItemPrice(*product) * item.Quantity;
        }
    }
    return total;
    
}; // TODO: Remove this method after extracting to PriceCalculator
double PriceCalculator::CalculateTax(double subtotal) const {
    return subtotal * TAX_RATE;
}
// TODO: Remove this method after extracting to PriceCalculator
double PriceCalculator::CalculateItemPrice(const Product& product) const
{
    double price = product.Price;
    switch (customer.priceLevel) 
    {
        case PriceLevel::Premium:
            price *= 0.9; // 10% off
            break;
        case PriceLevel::VIP:
            price *= 0.85; // 15% off
            break;
        default:
            break;
    }
    return price;
};
// TODO: Implement PriceCalculator class methods here
// TODO: Move the price calculation logic from CalculateSubtotal method
// TODO: Extract the price level discount logic into CalculateItemPrice method
// TODO: Move CalculateTax method implementation

ShoppingCart::ShoppingCart(const Customer& customer)
    : items(), customer(customer), discountCode(""), priceCalculator(customer, items) {}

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
    double subtotal = priceCalculator.CalculateSubtotal(products); // TODO: Update to use PriceCalculator after refactoring
    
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
    double subtotal = priceCalculator.CalculateSubtotal(products); // TODO: Update to use PriceCalculator after refactoring
    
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
    double subtotal = priceCalculator.CalculateSubtotal(products); // TODO: Update to use PriceCalculator after refactoring
    double tax = priceCalculator.CalculateTax(subtotal); // TODO: Update to use PriceCalculator after refactoring
    double discount = CalculateDiscount(subtotal);
    double shippingCost = CalculateShippingCost(products);
    double total = subtotal + tax - discount + shippingCost;
    int loyaltyPoints = CalculateLoyaltyPoints(products);

    return {subtotal, tax, discount, shippingCost, total, loyaltyPoints};
}