
# User Service — Deactivate Nonexistent User

## Overview

Extend UserService to handle unsuccessful user
deactivation using Test-Driven Development and
a fake in-memory repository in C++.

## Objective

Ensure that attempting to deactivate a nonexistent
user throws an appropriate exception without
modifying existing repository records.

## Business Rules

- Existing users can be successfully deactivated.
- Successful deactivation returns true.
- Nonexistent users cannot be deactivated.
- Invalid user IDs throw std::runtime_error.
- Failed operations preserve repository state.

## Exception Message

User not found

## Components

### UserService

Handles user registration, validation,
information updates, and deactivation.

### InMemoryUserRepository

Provides a working in-memory implementation
of the user repository for isolated testing.

### FindById

Retrieves an existing user using their unique ID.

### DeactivateUser

Checks whether the requested user exists before
removing the user from the repository.

Throws an exception when the user does not exist.

## Test Scenario

Input:
- Nonexistent User ID: 999

Expected Behavior:
- User lookup fails.
- std::runtime_error is thrown.
- Exception message is "User not found".
- Existing repository records remain unchanged.

## TDD Workflow

### Red

Write a failing test that attempts to deactivate
a nonexistent user and verifies the exception.

### Green

Implement user existence validation and throw
the required exception when no user is found.

### Refactor

Improve the implementation while preserving
successful deactivation and existing tests.

## Concepts Practiced

- Test-Driven Development
- Google Test
- Fake test doubles
- Dependency injection
- Repository design pattern
- In-memory data storage
- Exception handling
- std::runtime_error
- EXPECT_THROW
- EXPECT_STREQ
- Negative testing
- Defensive programming
- State verification
- CRUD operations
- Data integrity
- Regression testing
