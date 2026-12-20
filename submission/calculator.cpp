#include "calculator.h"

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {

constexpr std::string_view kAdd = "+";
constexpr std::string_view kSubtract = "-";
constexpr std::string_view kMultiply = "*";
constexpr std::string_view kDivide = "/";
constexpr std::string_view kPower = "**";

constexpr std::string_view kPrint = "=";
constexpr std::string_view kClear = "c";
constexpr std::string_view kAssign = ":";
constexpr std::string_view kSave = "s";
constexpr std::string_view kLoad = "l";
constexpr std::string_view kQuit = "q";

void PrintError(std::string_view message)
{
    std::cerr << "Error: " << message << '\n';
}

} // namespace

void Calculator::Set(Number number)
{
    current_number_ = number;
}

Number Calculator::GetNumber() const
{
    return current_number_;
}

void Calculator::Add(Number number)
{
    current_number_ += number;
}

void Calculator::Sub(Number number)
{
    current_number_ -= number;
}

void Calculator::Div(Number number)
{
    current_number_ /= number;
}

void Calculator::Mul(Number number)
{
    current_number_ *= number;
}

void Calculator::Pow(Number number)
{
    current_number_ = std::pow(current_number_, number);
}

std::string Calculator::GetNumberRepr() const
{
    return std::to_string(current_number_);
}

std::optional<Number> ReadNumber()
{
    Number value = 0;
    if (std::cin >> value) {
        return value;
    }

    PrintError("Numeric operand expected");
    return std::nullopt;
}

bool IsOperation(std::string_view token)
{
    return token == kAdd || token == kSubtract || token == kMultiply || token == kDivide ||
           token == kPower;
}

Number ApplyOperation(Number left_operand, std::string_view operation, Number right_operand)
{
    if (operation == kAdd) {
        return left_operand + right_operand;
    }

    if (operation == kSubtract) {
        return left_operand - right_operand;
    }

    if (operation == kMultiply) {
        return left_operand * right_operand;
    }

    if (operation == kDivide) {
        return left_operand / right_operand;
    }

    if (operation == kPower) {
        return std::pow(left_operand, right_operand);
    }

    throw std::invalid_argument("ApplyOperation: unknown operation");
}

bool RunCalculatorCycle()
{
    const std::optional<Number> first_number = ReadNumber();
    if (!first_number) {
        return false;
    }

    Calculator calculator;
    calculator.Set(*first_number);

    Number memory_number = 0;
    bool has_memory = false;

    std::string command;
    while (std::cin >> command) {
        if (IsOperation(command)) {
            const std::optional<Number> operand = ReadNumber();
            if (!operand) {
                return false;
            }

            if (command == kDivide && *operand == 0.0) {
                PrintError("Division by zero");
                return false;
            }

            if (command == kAdd) {
                calculator.Add(*operand);
            }
            else if (command == kSubtract) {
                calculator.Sub(*operand);
            }
            else if (command == kMultiply) {
                calculator.Mul(*operand);
            }
            else if (command == kDivide) {
                calculator.Div(*operand);
            }
            else {
                calculator.Pow(*operand);
            }
        }
        else if (command == kPrint) {
            std::cout << calculator.GetNumber() << '\n';
        }
        else if (command == kClear) {
            calculator.Set(0);
        }
        else if (command == kAssign) {
            const std::optional<Number> new_value = ReadNumber();
            if (!new_value) {
                return false;
            }

            calculator.Set(*new_value);
        }
        else if (command == kSave) {
            memory_number = calculator.GetNumber();
            has_memory = true;
        }
        else if (command == kLoad) {
            if (!has_memory) {
                PrintError("Memory is empty");
                return false;
            }

            calculator.Set(memory_number);
        }
        else if (command == kQuit) {
            return true;
        }
        else {
            PrintError("Unknown token " + command);
            return false;
        }
    }

    return false;
}
