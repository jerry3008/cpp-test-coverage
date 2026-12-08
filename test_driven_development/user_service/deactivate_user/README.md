
# User Service — Deactivate User

## Overview

Extend UserService to support user deactivation
using Test-Driven Development and a fake
in-memory repository in C++.

## Objective

Implement DeactivateUser() and verify that an
existing user is successfully removed from the
repository and that the method returns true.

## Components

### UserService

Handles user registration, duplicate email
validation, user information updates, and
user deactivation.

### InMemoryUserRepository

Provides a simplified working implementation
of a user repository without requiring a
persistent database.

### FindByEmail

Retrieves an existing user using their
email address.

### DeactivateUser

Locates and removes an existing user from
the repository and reports whether the
operation was successful.

## Test Scenario

Registered User:
- Name: John
- Email: test@example.com

Operation:
- DeactivateUser("test@example.com")

Expected Behavior:
- The user is removed from the repository.
- The method returns true.
- The removed user can no longer be retrieved.

## TDD Workflow

### Red

Write failing tests to verify successful
user removal and the expected return value.

### Green

Implement the minimum functionality required
to remove an existing user and return true.

### Refactor

Improve the implementation while preserving
existing functionality and passing tests.

## Concepts Practiced

- Test-Driven Development
- Google Test
- Fake test doubles
- Dependency injection
- Repository design pattern
- In-memory data storage
- State verification
- Boolean return values
- EXPECT_TRUE
- EXPECT_FALSE
- ASSERT_TRUE
- CRUD operations
- Data integrity
- Regression testing

## Benefits

- Eliminates persistent database dependencies.
- Enables isolated and repeatable unit tests.
- Verifies repository state changes.
- Separates business logic from data persistence.
- Improves application testability and maintainability.
