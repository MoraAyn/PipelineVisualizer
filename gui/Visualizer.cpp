#include "Visualizer.h"
#include "ui_mainwindow.h"

#include <QHeaderView>
#include <QTableWidget>

Visualizer::Visualizer(Ui::MainWindow* ui)
{
    this->ui = ui;

    // Запоминаем надписи пяти стадий
    stageLabels[0] = ui->fetchLabel;
    stageLabels[1] = ui->decodeLabel;
    stageLabels[2] = ui->executeLabel;
    stageLabels[3] = ui->memoryLabel;
    stageLabels[4] = ui->writebackLabel;

    // Настраиваем таблицу регистров
    ui->registerTable->setRowCount(RegisterFile::Count);
    ui->registerTable->setColumnCount(2);

    ui->registerTable->setHorizontalHeaderLabels(
        {"Регистр", "Значение"});

    ui->registerTable->verticalHeader()->hide();

    ui->registerTable->horizontalHeader()
        ->setSectionResizeMode(QHeaderView::Stretch);

    ui->registerTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers);

    // Заполняем таблицу регистров
    for (int i = 0; i < RegisterFile::Count; i++) {
        ui->registerTable->setItem(i, 0,
                                   new QTableWidgetItem("R" + QString::number(i)));

        ui->registerTable->setItem(i, 1,
                                   new QTableWidgetItem("0"));
    }

    // Настраиваем таблицу памяти
    ui->memoryTable->setRowCount(Memory::Size);
    ui->memoryTable->setColumnCount(2);

    ui->memoryTable->setHorizontalHeaderLabels(
        {"Адрес", "Значение"});

    ui->memoryTable->verticalHeader()->hide();

    ui->memoryTable->horizontalHeader()
        ->setSectionResizeMode(QHeaderView::Stretch);

    ui->memoryTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers);

    // Заполняем таблицу памяти
    for (int i = 0; i < Memory::Size; i++) {
        ui->memoryTable->setItem(i, 0,
                                 new QTableWidgetItem(QString::number(i)));

        ui->memoryTable->setItem(i, 1,
                                 new QTableWidgetItem("0"));
    }
}

void Visualizer::refresh(const Cpu& cpu)
{
    // Обновляем стадии конвейера
    for (int i = 0; i < 5; i++) {
        const Slot& slot = cpu.pipeline()[i];

        if (slot.instruction != nullptr) {
            stageLabels[i]->setText(
                QString::fromStdString(slot.instruction->text));

            stageLabels[i]->setStyleSheet(
                "background-color: steelblue; color: white;");
        }
        else {
            stageLabels[i]->setText("-");
            stageLabels[i]->setStyleSheet("");
        }
    }

    // Обновляем регистры
    for (int i = 0; i < RegisterFile::Count; i++) {
        ui->registerTable->item(i, 1)->setText(
            QString::number(cpu.registers().read(i)));
    }

    // Обновляем память
    for (int i = 0; i < Memory::Size; i++) {
        ui->memoryTable->item(i, 1)->setText(
            QString::number(cpu.memory().read(i)));
    }

    // Обновляем статистику
    const Stats& stats = cpu.stats();

    ui->cyclesLabel->setText(
        "Такты: " + QString::number(stats.cycles));

    ui->retiredLabel->setText(
        "Выполнено: " + QString::number(stats.retired));

    ui->ipcLabel->setText(
        "IPC: " + QString::number(stats.ipc(), 'f', 3));

    ui->stallsLabel->setText(
        "Остановки: " + QString::number(stats.stalls));

    ui->flushedLabel->setText(
        "Сбросы: " + QString::number(stats.flushed));
}
