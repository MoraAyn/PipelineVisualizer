#pragma once

#include <QMainWindow>
#include <QTimer>
#include <memory>
#include "core/Cpu.h"
#include "gui/Visualizer.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow* ui;

    Cpu cpu;
    std::unique_ptr<Visualizer> visualizer;
    QTimer* timer;

    void loadProgram();
    void stepProgram();
    void runProgram();
    void resetProgram();
    void stopProgram();
    void updateButtons();
};
