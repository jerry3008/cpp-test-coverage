
# User Registration Service — Extract ID Generation

## Overview

Refactor UserRegistrationService to separate random
ID generation from user registration business logic.

Update the data storage interface to ensure that
generated user IDs are stored alongside user data.

## Objectives

- Update IDataStore::Store() to accept a user ID.
- Introduce the IIDGenerator interface.
- Extract random ID generation into a concrete class.
- Inject the ID generator into UserRegistrationService.
- Enable deterministic unit testing.
- Verify that generated IDs are stored and returned.

## Components

### IDataStore

Defines the contract for storing user information
alongside its generated user ID.

### IIDGenerator

Defines an abstraction for generating user IDs.

### RandomIDGenerator

Provides the production implementation of ID generation.

### MockIDGenerator

Returns controlled ID values and verifies expected
interactions during unit testing.

### MockDataStore

Verifies that the generated user ID and user data
are passed to the storage dependency.

### UserDataNormalizer

Handles user data normalization independently
of the registration process.

### UserRegistrationService

Coordinates data normalization, ID generation,
data storage, and registration.

## Registration Workflow

1. Normalize user data.
2. Generate a user ID through IIDGenerator.
3. Store the generated ID alongside user data.
4. Return the generated ID to the caller.

## Test Scenario

Generated ID: USER-123

Expected Behavior:

- GenerateId() is called exactly once.
- Store() receives USER-123.
- User data is passed to the data store.
- ProcessUserRegistration() returns USER-123.
- Existing normalization behavior remains unchanged.

## Design Principles

- Single Responsibility Principle
- Dependency Inversion Principle
- Dependency Injection
- Separation of Concerns
- Interface-Based Programming
- Loose Coupling

## Concepts Practiced

- C++ refactoring
- Google Test
- Google Mock
- Abstract classes
- Pure virtual functions
- Virtual destructors
- Constructor dependency injection
- Random number generation
- Deterministic unit testing
- EXPECT_CALL
- MOCK_METHOD
- Interaction verification
- State verification
- Regression testing

## Benefits

- Predictable and repeatable unit tests.
- Replaceable ID generation implementations.
- Improved data integrity.
- Reduced coupling between components.
- Independent testing of registration logic.
- Improved maintainability and extensibility.
