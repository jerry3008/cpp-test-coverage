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

// TODO: Create a CartItem type that includes the fields:
//       - ProductId
//       - Quantity
//       Also include a default constructor

class CartItem
{
    public:
    std::string ProductId;
    int Quantity;
    CartItem() = default;
    CartItem(const std::string& productId, int quantity)
    : ProductId(productId), Quantity(quantity) {}
};
// TODO: Create a CartItemCollection which holds a map of items and exposes the methods:
//       - Add
//       - Update
//       - Remove
//       - GetAll
class CartItemCollection
{
    public:
    void Add(const std::string& productId, int quantity);
    
    void Update(const std::string& productId, int quantity);
    
    void Remove(const std::string& productId);
    
    std::vector<CartItem> GetAll() const;
    CartItemCollection() = default;
    private:
    std::unordered_map<std::string, CartItem> items;
    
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
    double CalculateSubtotal(const std::vector<Product>& products) const;
    double CalculateTax(double subtotal) const;
    void ApplyDiscountCode(const std::string& code);
    double CalculateDiscount(double subtotal) const;
    double CalculateShippingCost(const std::vector<Product>& products) const;
    int CalculateLoyaltyPoints(const std::vector<Product>& products) const;
    OrderSummary GetOrderSummary(const std::vector<Product>& products) const;

private:
    // TODO: Replace this with a CartItemCollection
   CartItemCollection items; // productId -> quantity
    Customer customer;
    std::string discountCode;
    static constexpr double taxRate = 0.1;
};

#endif  // MAIN_HPP_