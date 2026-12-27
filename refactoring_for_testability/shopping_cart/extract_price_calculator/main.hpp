#ifndef MAIN_HPP_
#define MAIN_HPP_

#include <string>
#include <vector>
#include <unordered_map>

enum class PriceLevel {
    Regular,
    Premium,
    VIP
};

class Product {
public:
    std::string Id;
    std::string Name;
    double Price;
    double Weight;
    std::string Category;
    bool InStock;

    Product(const std::string& id, const std::string& name, double price, double weight,
            const std::string& category, bool inStock)
        : Id(id), Name(name), Price(price), Weight(weight), Category(category), InStock(inStock) {}
};

class Customer {
public:
    std::string Id;
    std::string Name;
    std::string Email;
    std::string Address;
    int LoyaltyPoints;
    PriceLevel priceLevel;

    Customer(const std::string& id, const std::string& name, const std::string& email,
             const std::string& address, int loyaltyPoints, PriceLevel priceLevel)
        : Id(id), Name(name), Email(email), Address(address), LoyaltyPoints(loyaltyPoints),
          priceLevel(priceLevel) {}
};

class CartItem {
public:
    std::string ProductId;
    int Quantity;

    CartItem() = default;
    
    CartItem(const std::string& productId, int quantity)
        : ProductId(productId), Quantity(quantity) {}
};

class CartItemCollection {
public:
    CartItemCollection();
    void Add(const std::string& productId, int quantity);
    void Update(const std::string& productId, int quantity);
    void Remove(const std::string& productId);
    std::vector<CartItem> GetAll() const;
private:
    std::unordered_map<std::string, CartItem> items;
};

// TODO: Create PriceCalculator class here
// TODO: Move price calculation methods from ShoppingCart to this class
// TODO: Include CalculateItemPrice, CalculateSubtotal, and CalculateTax methods
// TODO: Add constructor that takes Customer and CartItemCollection references
// TODO: Move TAX_RATE constant from ShoppingCart to PriceCalculator
class PriceCalculator 
{
    private:
    const CartItemCollection& items;
    const Customer& customer;
    static constexpr double TAX_RATE = 0.1; 
    
    public:
    double CalculateSubtotal(const std::vector<Product>& products) const; // TODO: Remove this method after extracting to PriceCalculator
    double CalculateTax(double subtotal) const; // TODO: Remove this method after extracting to PriceCalculator
    double CalculateItemPrice(const Product& product) const;
    PriceCalculator(const Customer& Customer_, const CartItemCollection& CartItemCollection_ ):items(CartItemCollection_), customer(Customer_) {}
};
struct OrderSummary {
    double Subtotal;
    double Tax;
    double Discount;
    double ShippingCost;
    double Total;
    int LoyaltyPoints;
};

class ShoppingCart {
public:
    ShoppingCart(const Customer& customer);
    void AddItem(const Product& product, int quantity);
    void RemoveItem(const std::string& productId);
    void UpdateQuantity(const std::string& productId, int quantity);
    
    void ApplyDiscountCode(const std::string& code);
    double CalculateDiscount(double subtotal) const;
    double CalculateShippingCost(const std::vector<Product>& products) const;
    int CalculateLoyaltyPoints(const std::vector<Product>& products) const;
    OrderSummary GetOrderSummary(const std::vector<Product>& products) const;

private:
    CartItemCollection items;
    Customer customer;
    std::string discountCode;
    PriceCalculator priceCalculator;
    // TODO: Move this to PriceCalculator
    // TODO: Add PriceCalculator instance here
};

#endif  // MAIN_HPP_