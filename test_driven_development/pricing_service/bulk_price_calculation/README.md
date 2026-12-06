
# Pricing Service — Bulk Price Calculation

## Overview

Implement bulk currency conversion using Test-Driven
Development and Google Mock in C++.

The PricingService retrieves an exchange rate once
and reuses it to convert multiple monetary amounts.

## Objective

Implement CalculateBulkPrices() while ensuring that
the exchange rate service is called exactly once
for each bulk conversion operation.

## Test Scenario

Source Currency: USD
Target Currency: EUR
Mocked Exchange Rate: 1.5

Input:
[100, 200, 300]

Expected Output:
[150, 300, 450]

Expected GetRate Calls: 1

## Components

### PricingService

Handles individual and bulk currency conversions.

### ExchangeRateService

Provides currency exchange rates.

### MockExchangeRateService

Provides controlled exchange rates and verifies
expected method interactions during unit testing.

### CalculateBulkPrices

Retrieves the exchange rate once and applies it
to every amount in the input collection.

## TDD Workflow

### Red

Write a failing test that verifies the converted
amounts and the number of GetRate() calls.

### Green

Implement the minimum bulk conversion logic
required to satisfy the test.

### Refactor

Optimize vector memory allocation using reserve()
while preserving existing functionality.

## Performance Considerations

- Retrieve the exchange rate outside the loop.
- Avoid redundant dependency calls.
- Reuse the same exchange rate for all amounts.
- Reduce unnecessary vector reallocations.
- Maintain O(N) overall time complexity.

## Concepts Practiced

- Test-Driven Development
- Google Test
- Google Mock
- Mock objects
- Test doubles
- Dependency injection
- Interaction verification
- EXPECT_CALL
- Times
- WillOnce
- Return
- ElementsAre
- STL vectors
- Memory allocation optimization
- Batch processing
- Regression testing
