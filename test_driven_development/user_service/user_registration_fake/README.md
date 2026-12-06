
# User Service — User Registration Using a Fake Repository

## Overview

Implement user registration functionality using
Test-Driven Development and a fake repository in C++.

The InMemoryUserRepository acts as a simplified
replacement for a persistent database.

## Objective

Implement RegisterUser() and verify that newly
registered users are successfully stored and
retrievable through the repository.

## Components

### IUserRepository

Defines the contract for user persistence
and retrieval operations.

### InMemoryUserRepository

Provides a working in-memory implementation
of the user repository.

Stores users without requiring a persistent
database or external infrastructure.

### UserService

Handles user registration business logic
using an injected repository dependency.

### RegisterUser

Creates a user and stores the user through
the repository interface.

## Test Scenario

Input:
- Name: Jerry
- Email: jerry@example.com

Expected Behavior:
- User is successfully registered.
- User exists in the repository.
- Stored user details match the registration input.

## TDD Workflow

### Red

Write a failing test that verifies successful
user registration and repository state.

### Green

Implement the minimum registration logic
required to make the test pass.

### Refactor

Improve the implementation while preserving
existing functionality and passing tests.

## Concepts Practiced

- Test-Driven Development
- Google Test
- Test doubles
- Fake objects
- Dependency injection
- Repository design pattern
- Dependency Inversion Principle
- In-memory data storage
- State verification
- std::unordered_map
- std::optional
- Database dependency isolation
- Regression testing

## Benefits

- Eliminates database requirements during unit testing.
- Enables fast and repeatable tests.
- Supports realistic repository behavior.
- Reduces dependency on external infrastructure.
- Improves application testability and maintainability.
