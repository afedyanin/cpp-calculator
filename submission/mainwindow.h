#pragma once

#include "calculator.h"

#include <QMainWindow>
#include <QString>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

enum class Operation {
    NO_OPERATION,
    ADDITION,
    SUBTRACTION,
    MULTIPLICATION,
    DIVISION,
    POWER
};

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void OnDigitClicked();
    void OnDotClicked();
    void OnSignClicked();
    void OnBackspaceClicked();
    void OnOperationClicked();
    void OnEqualsClicked();
    void OnClearClicked();
    void OnMemorySaveClicked();
    void OnMemoryRecallClicked();
    void OnMemoryClearClicked();

private:
    void SetText(const QString& text);
    void AddText(const QString& suffix);
    void SetOperation(Operation operation);

    Ui::MainWindow* ui_;
    Calculator calculator_;
    QString input_number_;
    Number active_number_ = 0;
    Operation current_operation_ = Operation::NO_OPERATION;
    Number memory_number_ = 0;
    bool has_memory_ = false;
};
