#pragma once

#include <QWidget>
#include <QLabel>
#include <QTableWidget>

#include "../core/Cpu.h"

class Visualizer : public QWidget {
public:
    explicit Visualizer(QWidget* parent = nullptr);

    void refresh(const Cpu& cpu);

private:
    QLabel* stageLabels[5];
    QTableWidget* registerTable;
    QTableWidget* memoryTable;
    QLabel* statsLabel;
};
