
# User Service — Update User Name

## Overview

Extend UserService to support updating the name
of an existing registered user using Test-Driven
Development and a fake in-memory repository.

## Objective

Implement updateUserName() and verify that an
existing user's name can be modified without
altering other user attributes.

## Components

### UserService

Handles user registration, duplicate email
validation, and user information updates.

### InMemoryUserRepository

Provides a simplified working implementation
of a user repository without requiring a
persistent database.

### FindByEmail

Retrieves an existing user using their email address.

### updateUserName

Retrieves an existing user, updates the name,
and preserves the remaining user attributes.

## Test Scenario

Original User:
- Name: John
- Email: test@example.com

Updated User:
- Name: James
- Email: test@example.com

Expected Behavior:
- User name is successfully updated.
- Email address remains unchanged.
- Other user attributes remain unchanged.
- No additional user record is created.

## TDD Workflow

### Red

Write a failing test that verifies the user's
name can be updated successfully.

### Green

Implement the minimum functionality required
to retrieve and update an existing user.

### Refactor

Improve the implementation while preserving
existing registration and validation behavior.

## Concepts Practiced

- Test-Driven Development
- Google Test
- Fake test doubles
- Dependency injection
- Repository design pattern
- In-memory data storage
- State verification
- Data integrity
- User attribute modification
- Exception handling
- CRUD operations
- Regression testing

## Benefits

- Eliminates persistent database dependencies.
- Enables isolated and repeatable unit tests.
- Preserves existing user information.
- Improves application maintainability.
- Separates business logic from data persistence.
