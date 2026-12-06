
# User Service — Duplicate Email Validation

## Overview

Extend the UserService registration functionality
to prevent users from registering with duplicate
email addresses.

Use an InMemoryUserRepository as a fake test double
to validate registration behavior without relying
on a persistent database.

## Objective

Ensure that every registered user has a unique
email address and that duplicate registration
attempts throw the appropriate exception.

## Business Rules

- Users can register with unique email addresses.
- Existing email addresses cannot be registered again.
- Duplicate registration throws std::runtime_error.
- Failed registration must not modify existing users.

## Exception Message

User with this email already exists

## Components

### UserService

Handles user registration and duplicate email
validation.

### InMemoryUserRepository

Provides a simplified working implementation
of a user repository for testing.

### FindByEmail

Searches the repository for an existing user
with the specified email address.

### RegisterUser

Checks whether the email already exists before
creating and storing a new user.

## TDD Workflow

### Red

Write a failing test that attempts to register
two users with the same email address.

### Green

Implement duplicate email validation using
FindByEmail() and throw std::runtime_error
when an existing user is found.

### Refactor

Improve the implementation while preserving
existing functionality and passing tests.

## Concepts Practiced

- Test-Driven Development
- Google Test
- Fake test doubles
- In-memory repositories
- Repository design pattern
- Dependency injection
- Business rule validation
- Exception handling
- std::runtime_error
- EXPECT_THROW
- EXPECT_STREQ
- State verification
- Regression testing
- Data integrity
