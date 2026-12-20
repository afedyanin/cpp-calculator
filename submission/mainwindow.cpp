#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QPushButton>

namespace {

QString RemoveLeadingZeroes(const QString& text)
{
    for (qsizetype i = 0; i < text.size(); ++i) {
        if (text[i] != '0') {
            return text.mid(i);
        }
    }
    return "";
}

QString NormalizeNumber(const QString& text)
{
    if (text.isEmpty() || text == "-") {
        return "0";
    }
    if (text.startsWith('.')) {
        return NormalizeNumber("0" + text);
    }
    if (text.startsWith('-')) {
        const QString unsigned_text = NormalizeNumber(text.mid(1));
        if (unsigned_text == "0") {
            return "0";
        }
        return "-" + unsigned_text;
    }
    if (text.startsWith('0') && !text.startsWith("0.")) {
        return NormalizeNumber(RemoveLeadingZeroes(text));
    }
    return text;
}

QString OperationToString(Operation operation)
{
    switch (operation) {
    case Operation::NO_OPERATION:
        return "";
    case Operation::ADDITION:
        return "+";
    case Operation::DIVISION:
        return "÷";
    case Operation::MULTIPLICATION:
        return "×";
    case Operation::SUBTRACTION:
        return "−";
    case Operation::POWER:
        return "^";
    }
    return "";
}

} // namespace

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), ui_(new Ui::MainWindow)
{
    ui_->setupUi(this);

    connect(ui_->btn_0, &QPushButton::clicked, this, &MainWindow::OnDigitClicked);
    connect(ui_->btn_1, &QPushButton::clicked, this, &MainWindow::OnDigitClicked);
    connect(ui_->btn_2, &QPushButton::clicked, this, &MainWindow::OnDigitClicked);
    connect(ui_->btn_3, &QPushButton::clicked, this, &MainWindow::OnDigitClicked);
    connect(ui_->btn_4, &QPushButton::clicked, this, &MainWindow::OnDigitClicked);
    connect(ui_->btn_5, &QPushButton::clicked, this, &MainWindow::OnDigitClicked);
    connect(ui_->btn_6, &QPushButton::clicked, this, &MainWindow::OnDigitClicked);
    connect(ui_->btn_7, &QPushButton::clicked, this, &MainWindow::OnDigitClicked);
    connect(ui_->btn_8, &QPushButton::clicked, this, &MainWindow::OnDigitClicked);
    connect(ui_->btn_9, &QPushButton::clicked, this, &MainWindow::OnDigitClicked);

    connect(ui_->btn_dot, &QPushButton::clicked, this, &MainWindow::OnDotClicked);
    connect(ui_->btn_sign, &QPushButton::clicked, this, &MainWindow::OnSignClicked);
    connect(ui_->btn_backspace, &QPushButton::clicked, this, &MainWindow::OnBackspaceClicked);

    connect(ui_->btn_add, &QPushButton::clicked, this, &MainWindow::OnOperationClicked);
    connect(ui_->btn_subtract, &QPushButton::clicked, this, &MainWindow::OnOperationClicked);
    connect(ui_->btn_multiply, &QPushButton::clicked, this, &MainWindow::OnOperationClicked);
    connect(ui_->btn_divide, &QPushButton::clicked, this, &MainWindow::OnOperationClicked);
    connect(ui_->btn_power, &QPushButton::clicked, this, &MainWindow::OnOperationClicked);

    connect(ui_->btn_equals, &QPushButton::clicked, this, &MainWindow::OnEqualsClicked);
    connect(ui_->btn_clear, &QPushButton::clicked, this, &MainWindow::OnClearClicked);
    connect(ui_->btn_ms, &QPushButton::clicked, this, &MainWindow::OnMemorySaveClicked);
    connect(ui_->btn_mr, &QPushButton::clicked, this, &MainWindow::OnMemoryRecallClicked);
    connect(ui_->btn_mc, &QPushButton::clicked, this, &MainWindow::OnMemoryClearClicked);

    ui_->l_memory->setText("");
    ui_->l_formula->setText("");
    SetText("0");
}

MainWindow::~MainWindow()
{
    delete ui_;
}

void MainWindow::SetText(const QString& text)
{
    input_number_ = NormalizeNumber(text);
    ui_->l_result->setText(input_number_);
    active_number_ = input_number_.toDouble();
}

void MainWindow::AddText(const QString& suffix)
{
    if (current_operation_ == Operation::NO_OPERATION) {
        ui_->l_formula->clear();
    }
    SetText(input_number_ + suffix);
}

void MainWindow::SetOperation(Operation operation)
{
    if (current_operation_ == Operation::NO_OPERATION) {
        calculator_.Set(active_number_);
        input_number_.clear();
    }

    current_operation_ = operation;
    ui_->l_formula->setText(QString("%1 %2")
                                .arg(QString::number(calculator_.GetNumber()))
                                .arg(OperationToString(current_operation_)));
}

void MainWindow::OnDigitClicked()
{
    auto* button = qobject_cast<QPushButton*>(sender());
    if (button != nullptr) {
        AddText(button->text());
    }
}

void MainWindow::OnDotClicked()
{
    if (!input_number_.contains('.')) {
        AddText(".");
    }
}

void MainWindow::OnSignClicked()
{
    if (input_number_.isEmpty()) {
        return;
    }
    if (input_number_.startsWith("-")) {
        SetText(input_number_.mid(1));
    } else {
        SetText("-" + input_number_);
    }
}

void MainWindow::OnBackspaceClicked()
{
    if (input_number_.isEmpty()) {
        return;
    }
    input_number_.chop(1);
    SetText(input_number_);
}

void MainWindow::OnOperationClicked()
{
    const QObject* clicked_button = sender();
    if (clicked_button == ui_->btn_add) {
        SetOperation(Operation::ADDITION);
    } else if (clicked_button == ui_->btn_subtract) {
        SetOperation(Operation::SUBTRACTION);
    } else if (clicked_button == ui_->btn_multiply) {
        SetOperation(Operation::MULTIPLICATION);
    } else if (clicked_button == ui_->btn_divide) {
        SetOperation(Operation::DIVISION);
    } else if (clicked_button == ui_->btn_power) {
        SetOperation(Operation::POWER);
    }
}

void MainWindow::OnEqualsClicked()
{
    if (current_operation_ == Operation::NO_OPERATION) {
        return;
    }

    ui_->l_formula->setText(QString("%1 %2 %3 =")
                                .arg(QString::number(calculator_.GetNumber()))
                                .arg(OperationToString(current_operation_))
                                .arg(QString::number(active_number_)));

    switch (current_operation_) {
    case Operation::ADDITION:
        calculator_.Add(active_number_);
        break;
    case Operation::SUBTRACTION:
        calculator_.Sub(active_number_);
        break;
    case Operation::MULTIPLICATION:
        calculator_.Mul(active_number_);
        break;
    case Operation::DIVISION:
        calculator_.Div(active_number_);
        break;
    case Operation::POWER:
        calculator_.Pow(active_number_);
        break;
    case Operation::NO_OPERATION:
        break;
    }

    active_number_ = calculator_.GetNumber();
    ui_->l_result->setText(QString::number(active_number_));
    input_number_.clear();
    current_operation_ = Operation::NO_OPERATION;
}

void MainWindow::OnClearClicked()
{
    current_operation_ = Operation::NO_OPERATION;
    ui_->l_formula->clear();
    SetText("0");
}

void MainWindow::OnMemorySaveClicked()
{
    memory_number_ = active_number_;
    has_memory_ = true;
    ui_->l_memory->setText("M");
}

void MainWindow::OnMemoryRecallClicked()
{
    if (!has_memory_) {
        return;
    }
    active_number_ = memory_number_;
    input_number_.clear();
    ui_->l_result->setText(QString::number(active_number_));
}

void MainWindow::OnMemoryClearClicked()
{
    has_memory_ = false;
    memory_number_ = 0;
    ui_->l_memory->clear();
}
