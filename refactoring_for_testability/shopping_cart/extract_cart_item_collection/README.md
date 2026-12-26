
# Shopping Cart — Extract Cart Item Collection

## Overview

Refactor the ShoppingCart class by extracting item
management responsibilities into a dedicated
CartItemCollection class.

The exercise demonstrates how to improve software
maintainability through the Single Responsibility
Principle and Extract Class refactoring.

## Objectives

- Separate item management from shopping cart logic.
- Introduce the CartItemCollection class.
- Encapsulate the underlying item container.
- Delegate item operations through composition.
- Preserve existing shopping cart behavior.
- Enable independent unit testing.

## Components

### CartItemCollection

Responsible for managing shopping cart items.

Supported operations:

- AddItem()
- RemoveItem()
- UpdateQuantity()
- GetItem()
- GetItemCount()
- Clear()

### ShoppingCart

Responsible for coordinating shopping cart operations,
calculating totals, and applying discounts.

Delegates item management to CartItemCollection.

## Refactoring Approach

1. Identify item management responsibilities.
2. Extract the item container into a separate class.
3. Move item management methods into the new class.
4. Introduce composition within ShoppingCart.
5. Delegate existing public operations.
6. Verify existing behavior through regression tests.
7. Test CartItemCollection independently.

## Design Principles

- Single Responsibility Principle
- Separation of Concerns
- Extract Class
- Composition
- Delegation
- Encapsulation
- Clean Code

## Concepts Practiced

- Modern C++
- Object-oriented design
- STL containers
- std::unordered_map
- Structured bindings
- Const correctness
- Exception handling
- Google Test
- Unit testing
- Regression testing
- Refactoring for testability

## Benefits

- Reduced ShoppingCart complexity.
- Improved code readability and maintainability.
- Independent testing of item management.
- Better separation of business responsibilities.
- Easier implementation of future requirements.
- Preservation of existing application behavior.
