
# Shopping Cart — Extract Price Calculator

## Overview

Refactor the ShoppingCart class by extracting
pricing responsibilities into a dedicated
PriceCalculator class.

This exercise demonstrates how to improve software
maintainability, readability, and testability
through the Single Responsibility Principle
and Extract Class refactoring.

## Objectives

- Separate pricing logic from shopping cart operations.
- Introduce a dedicated PriceCalculator class.
- Extract subtotal and tax calculations.
- Delegate pricing operations through composition.
- Preserve existing application behavior.
- Enable independent unit testing.

## Components

### ShoppingCart

Coordinates shopping cart operations and delegates
item management and pricing calculations to
specialized components.

### CartItemCollection

Responsible for managing shopping cart items,
including adding, removing, retrieving, and
updating item quantities.

### PriceCalculator

Responsible for calculating shopping cart prices.

Supported operations:

- CalculateSubtotal()
- CalculateTax()
- CalculateTotal()

## Pricing Workflow

1. Retrieve items from CartItemCollection.
2. Calculate the subtotal using item prices
   and quantities.
3. Calculate the applicable tax.
4. Calculate the final total.
5. Return the calculated amount.

## Refactoring Approach

1. Identify existing pricing responsibilities.
2. Introduce the PriceCalculator class.
3. Extract subtotal and tax calculation logic.
4. Introduce composition within ShoppingCart.
5. Delegate pricing operations.
6. Preserve existing business rules.
7. Run existing regression tests.
8. Test PriceCalculator independently.

## Testing Scenarios

- Subtotal calculation.
- Tax calculation.
- Total price calculation.
- Empty shopping cart.
- Preservation of existing pricing behavior.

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
- Reference parameters
- Constant member functions
- Structured bindings
- STL containers
- Google Test
- Unit testing
- Regression testing
- Refactoring for testability

## Benefits

- Reduced ShoppingCart complexity.
- Improved code readability.
- Independent testing of pricing operations.
- Reusable calculation logic.
- Improved maintainability and extensibility.
- Preservation of existing application behavior.