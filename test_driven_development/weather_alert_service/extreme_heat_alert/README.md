
# Weather Alert Service — Extreme Heat Alert

## Overview

Implement and test a WeatherAlertService using a stubbed
weather service to simulate extreme heat conditions.

This exercise introduces stubs as test doubles within
Test-Driven Development in C++.

## Objective

Verify that WeatherAlertService returns the appropriate
extreme heat alert when the temperature exceeds the
specified threshold.

## Components

### IWeatherService

Defines the contract for retrieving weather information.

### StubWeatherService

Provides controlled weather data without accessing
a real weather API.

### SetWeather

Configures predetermined weather conditions for testing.

### WeatherAlertService

Evaluates weather conditions and determines whether
an alert should be returned.

### ShouldSendAlert

Returns the appropriate alert message based on
the supplied weather conditions.

## Test Scenario

Simulated Temperature: 36 degrees Celsius

Expected Result: Extreme heat alert

## TDD Workflow

### Red

Write a failing test that configures the stubbed weather
service to return a temperature of 36 degrees Celsius.

Verify that ShouldSendAlert returns the expected message.

### Green

Implement the minimum conditional logic required
to make the test pass.

### Refactor

Improve the implementation while preserving
existing functionality and passing tests.

## Concepts Practiced

- Test-Driven Development
- Google Test
- Test doubles
- Stub objects
- Dependency injection
- Interface-based programming
- Controlled test data
- Conditional business logic
- Boundary-value testing
- External API isolation
- Deterministic unit testing
- Regression testing

## Benefits

- Eliminates dependency on live weather APIs.
- Provides predictable and repeatable test results.
- Enables testing of extreme weather conditions.
- Reduces external infrastructure requirements.
- Improves application testability and maintainability.
