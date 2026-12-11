#pragma once

#include "../core/Cpu.h"
#include <QLabel>

namespace Ui {
class MainWindow;
}

class Visualizer {
public:
    explicit Visualizer(Ui::MainWindow* ui);

    void refresh(const Cpu& cpu);

private:
    Ui::MainWindow* ui;
    QLabel* stageLabels[5];
};
