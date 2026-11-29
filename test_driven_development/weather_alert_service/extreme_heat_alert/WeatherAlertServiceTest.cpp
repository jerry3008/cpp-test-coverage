#include <gtest/gtest.h>
#include "../src/main.hpp"

class WeatherServiceStub : public IWeatherService
{
public:
    void SetWeather(int temperature, const std::string& conditions)
    {
        _temperature = temperature;
        _conditions = conditions;
    }

    WeatherData GetCurrentWeather(const std::string& location) override
    {
        return WeatherData{_temperature, _conditions};
    }

private:
    int _temperature = 20;
    std::string _conditions = "sunny";
};

class WeatherAlertServiceTests : public ::testing::Test
{
protected:
    WeatherServiceStub weatherService;
    WeatherAlertService alertService{&weatherService};

    WeatherAlertServiceTests() = default;
    ~WeatherAlertServiceTests() override = default;
};

TEST_F(WeatherAlertServiceTests, ShouldReturnHeatWarningWhenTemperatureIsAbove35)
{
    // Arrange
    // TODO: Configure the weatherService to return temperature 36 and condition "sunny" 
    // TODO: Use the SetWeather method on the weatherService object
    weatherService.SetWeather(36,"sunny");
    // Act
    // TODO: Call the ShouldSendAlert method on the alertService with location "London"
    // TODO: Store the result in a variable called alert
    auto alert =  alertService.ShouldSendAlert("London");
    // Assert
    // TODO: Use EXPECT_EQ to check if alert equals "Extreme heat warning. Stay hydrated!"
     EXPECT_EQ("Extreme heat warning. Stay hydrated!", alert);
}