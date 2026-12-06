
# Weather Alert Service — Freezing Weather Alert

## Overview

Extend WeatherAlertService to detect freezing conditions
while preserving the existing extreme heat alert functionality.

Use a stubbed weather service to simulate different
temperature conditions without accessing a live weather API.

## Objective

Implement and test temperature-based weather alerts using
Test-Driven Development and stub test doubles.

## Business Rules

| Temperature | Expected Behavior |
|-------------|-------------------|
| Below 0°C | Freezing warning |
| 0°C to 35°C | No alert |
| Above 35°C | Heat warning |

## Components

### WeatherServiceStub

Provides controlled weather data through SetWeather(),
allowing tests to simulate specific temperature conditions.

### WeatherAlertService

Evaluates the supplied weather conditions and determines
whether a weather alert should be returned.

### ShouldSendAlert

Returns the appropriate alert message based on
the configured temperature thresholds.

## TDD Workflow

### Red

Write a failing test that simulates freezing conditions
and verifies the expected freezing warning.

### Green

Extend ShouldSendAlert() with the minimum conditional
logic required to make the test pass.

### Refactor

Improve the implementation while preserving existing
heat alert functionality and passing tests.

## Test Scenarios

- Temperature below zero.
- Temperature equal to zero.
- Temperature within the normal range.
- Temperature equal to 35 degrees Celsius.
- Temperature above 35 degrees Celsius.

## Concepts Practiced

- Test-Driven Development
- Google Test
- Test doubles
- Stub objects
- Dependency injection
- Conditional business logic
- Boundary-value analysis
- Controlled test data
- Regression testing
- Deterministic unit testing
- External API isolation
