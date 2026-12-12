
# User Registration Service — Extract Data Normalization

## Overview

Refactor UserRegistrationService to separate data
normalization from user registration business logic.

The exercise focuses on improving code readability,
maintainability, reusability, and testability.

## Objective

Extract the existing normalization logic from
ProcessUserRegistration() into a dedicated
UserDataNormalizer class or function.

## Components

### UserRegistrationService

Coordinates the user registration process and
delegates data normalization to a separate component.

### UserDataNormalizer

Handles the normalization of user attributes,
including usernames, email addresses, and addresses.

### ProcessUserRegistration

Processes user registration without directly
implementing individual normalization operations.

## Refactoring Approach

1. Identify existing data normalization logic.
2. Extract the logic into a dedicated component.
3. Replace inline normalization with a method call.
4. Preserve existing formatting behavior.
5. Verify that all existing tests continue to pass.
6. Test the extracted normalization logic independently.

## Design Principles

- Single Responsibility Principle
- Separation of Concerns
- Extract Method
- Extract Class
- Code Reusability
- Clean Code

## Concepts Practiced

- C++ refactoring
- Google Test
- Unit testing
- Regression testing
- Static member functions
- String manipulation
- Data normalization
- Reference parameters
- STL algorithms
- std::transform
- std::tolower
- Business logic separation

## Benefits

- Improved code readability.
- Reduced method complexity.
- Independent testing of normalization logic.
- Reusable data formatting operations.
- Improved maintainability.
- Reduced risk of inconsistent data formatting.
- Preservation of existing application behavior.
