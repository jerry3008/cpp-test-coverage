
# Shopping Cart — Extract Discount Calculator

## Overview

Refactor the ShoppingCart class by extracting
discount-related responsibilities into a dedicated
DiscountCalculator class.

This exercise demonstrates how to improve software
maintainability, readability, and testability
through the Single Responsibility Principle
and Extract Class refactoring.

## Objectives

- Separate discount logic from shopping cart operations.
- Introduce a dedicated DiscountCalculator class.
- Encapsulate discount codes and discount rates.
- Extract discount amount calculations.
- Delegate discount operations through composition.
- Preserve existing application behavior.
- Enable independent unit testing.

## Components

### ShoppingCart

Coordinates shopping cart operations and delegates
responsibilities to specialized components.

### CartItemCollection

Manages adding, removing, retrieving, and updating
shopping cart items.

### PriceCalculator

Handles subtotal and tax calculations.

### DiscountCalculator

Manages available discount codes, applied discount
rates, and discount amount calculations.

Supported operations:

- ApplyDiscountCode()
- CalculateDiscount()

## Discount Workflow

1. Receive a discount code.
2. Look up the associated discount rate.
3. Apply the discount according to existing rules.
4. Calculate the discount amount using the subtotal.
5. Return the discount amount to ShoppingCart.
6. Calculate the final total using existing pricing rules.

## Refactoring Approach

1. Identify existing discount responsibilities.
2. Introduce the DiscountCalculator class.
3. Extract discount rates and associated state.
4. Move discount application and calculation methods.
5. Introduce composition within ShoppingCart.
6. Delegate existing discount operations.
7. Preserve existing business rules.
8. Run existing regression tests.

## Testing Scenarios

- Applying valid discount codes.
- Handling invalid discount codes.
- Calculating discount amounts.
- Calculating totals without discounts.
- Handling an empty shopping cart.
- Preserving existing pricing and tax behavior.

## Design Principles

- Single Responsibility Principle
- Separation of Concerns
- Extract Class
- Composition
- Delegation
- Encapsulation
- Const Correctness
- Clean Code

## Concepts Practiced

- Modern C++
- Object-oriented design
- STL containers
- std::unordered_map
- Hash-based lookup
- Exception handling
- State management
- Google Test
- Unit testing
- Regression testing
- Refactoring for testability

## Benefits

- Reduced ShoppingCart complexity.
- Improved code readability and maintainability.
- Centralized discount management.
- Independent testing of discount operations.
- Easier extension of discount policies.
- Reduced coupling between components.
- Preservation of existing application behavior.
