#pragma once

#include <optional>
#include <string>
#include <string_view>

using Number = double;

// Калькулятор: хранит текущее число.
class Calculator {
  public:
    // Заменяет текущее число на number.
    void Set(Number number);

    // Возвращает текущий результат вычислений.
    [[nodiscard]] Number GetNumber() const;

    // Прибавляет number к текущему результату.
    void Add(Number number);

    // Вычитает number из текущего результата.
    void Sub(Number number);

    // Делит текущий результат на number.
    void Div(Number number);

    // Умножает текущий результат на number.
    void Mul(Number number);

    // Возводит текущий результат в степень number.
    void Pow(Number number);

    // Возвращает текущий результат как std::string через std::to_string.
    [[nodiscard]] std::string GetNumberRepr() const;

  private:
    Number current_number_ = 0;
};

// Читает число из стандартного ввода.
// Возвращает std::nullopt, если ввод не является числом.
[[nodiscard]] std::optional<Number> ReadNumber();

// Проверяет, является ли токен бинарной операцией (+, -, *, /, **).
[[nodiscard]] bool IsOperation(std::string_view token);

// Применяет бинарную операцию к операндам.
// Предусловие: IsOperation(operation) == true,
// иначе выбрасывается std::invalid_argument.
[[nodiscard]] Number ApplyOperation(Number left_operand, std::string_view operation,
                                    Number right_operand);

// Запускает цикл калькулятора.
// Возвращает true, если работа завершилась штатно командой q,
// и false, если из-за ошибки или окончания ввода.
[[nodiscard]] bool RunCalculatorCycle();
