
# Shopping Cart — Isolated Calculator Unit Tests

## Overview

Implement isolated unit tests for the extracted
DiscountCalculator and PriceCalculator classes.

This exercise demonstrates how refactoring large
classes into smaller, focused components improves
software testability and maintainability.

## Objectives

- Implement independent DiscountCalculator tests.
- Implement independent PriceCalculator tests.
- Verify individual pricing and discount rules.
- Test normal conditions and edge cases.
- Reduce unnecessary test dependencies.
- Preserve existing ShoppingCart behavior.

## Architecture

ShoppingCart delegates responsibilities to five
specialized components:

- CartItemCollection
- PriceCalculator
- DiscountCalculator
- ShippingCalculator
- LoyaltyPointsCalculator

## Components

### DiscountCalculator

Responsible for managing discount codes, discount
rates, and discount amount calculations.

Test scenarios:

- Valid discount codes.
- No discount applied.
- Invalid discount codes.
- Zero subtotal.
- Different discount rates.

### PriceCalculator

Responsible for subtotal and tax calculations.

Test scenarios:

- Single item subtotal.
- Multiple item subtotal.
- Tax calculation.
- Empty shopping cart.
- Zero tax rate.

### ShippingCalculator

Responsible for shipping cost calculations.
Existing tests are provided.

### LoyaltyPointsCalculator

Responsible for calculating customer loyalty points.
Existing tests are provided.

## Testing Approach

Use the Arrange-Act-Assert pattern to structure
isolated and repeatable unit tests.

### Arrange

Initialize the required calculator and input data.

### Act

Execute the calculation or operation being tested.

### Assert

Verify the result against the expected behavior.

## Design Principles

- Single Responsibility Principle
- Separation of Concerns
- Composition
- Delegation
- Encapsulation
- Extract Class
- Clean Code

## Concepts Practiced

- Modern C++
- Google Test
- Unit testing
- Isolated testing
- Regression testing
- Arrange-Act-Assert pattern
- State verification
- Edge-case testing
- Exception testing
- EXPECT_DOUBLE_EQ
- EXPECT_THROW
- Refactoring for testability

## Benefits

- Smaller and more focused unit tests.
- Reduced test setup complexity.
- Independent verification of business rules.
- Improved failure diagnosis.
- Improved code maintainability.
- Easier extension of pricing and discount policies.
- Reduced coupling between components.
