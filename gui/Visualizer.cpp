#include "Visualizer.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>

Visualizer::Visualizer(QWidget* parent)
    : QWidget(parent)
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    // Создаём пять стадий конвейера
    QHBoxLayout* stageLayout = new QHBoxLayout;

    QString names[5] = {
        "Fetch",
        "Decode",
        "Execute",
        "Memory",
        "Writeback"
    };

    for (int i = 0; i < 5; i++) {
        QVBoxLayout* column = new QVBoxLayout;

        QLabel* title = new QLabel(names[i]);
        title->setAlignment(Qt::AlignCenter);

        stageLabels[i] = new QLabel("-");
        stageLabels[i]->setAlignment(Qt::AlignCenter);
        stageLabels[i]->setMinimumHeight(70);
        stageLabels[i]->setWordWrap(true);

        column->addWidget(title);
        column->addWidget(stageLabels[i]);

        stageLayout->addLayout(column, 1);
    }

    mainLayout->addLayout(stageLayout);

    // Создаём таблицы регистров и памяти
    QHBoxLayout* tablesLayout = new QHBoxLayout;

    registerTable = new QTableWidget(RegisterFile::Count, 2);
    memoryTable = new QTableWidget(Memory::Size, 2);

    registerTable->setHorizontalHeaderLabels(
        {"Регистр", "Значение"});

    memoryTable->setHorizontalHeaderLabels(
        {"Адрес памяти", "Значение"});

    registerTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch);

    memoryTable->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch);

    registerTable->verticalHeader()->hide();
    memoryTable->verticalHeader()->hide();

    // Запрещаем ручное изменение значений
    registerTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers);

    memoryTable->setEditTriggers(
        QAbstractItemView::NoEditTriggers);

    // Заполняем таблицу регистров
    for (int i = 0; i < RegisterFile::Count; i++) {
        registerTable->setItem(i, 0,
                               new QTableWidgetItem("R" + QString::number(i)));

        registerTable->setItem(i, 1,
                               new QTableWidgetItem("0"));
    }

    // Заполняем таблицу памяти
    for (int i = 0; i < Memory::Size; i++) {
        memoryTable->setItem(i, 0,
                             new QTableWidgetItem(QString::number(i)));

        memoryTable->setItem(i, 1,
                             new QTableWidgetItem("0"));
    }

    tablesLayout->addWidget(registerTable);
    tablesLayout->addWidget(memoryTable);

    mainLayout->addLayout(tablesLayout);

    // Создаём надпись со статистикой
    statsLabel = new QLabel;
    statsLabel->setWordWrap(true);

    mainLayout->addWidget(statsLabel);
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

            stageLabels[i]->setStyleSheet(
                "border: 1px solid gray;");
        }
    }

    // Обновляем регистры
    for (int i = 0; i < RegisterFile::Count; i++) {
        registerTable->item(i, 1)->setText(
            QString::number(cpu.registers().read(i)));
    }

    // Обновляем память
    for (int i = 0; i < Memory::Size; i++) {
        memoryTable->item(i, 1)->setText(
            QString::number(cpu.memory().read(i)));
    }

    // Обновляем статистику
    const Stats& stats = cpu.stats();

    statsLabel->setText(
        QString("Такты: %1 | Выполнено: %2 | IPC: %3"
                " | Остановки: %4 | Сбросы: %5")
            .arg(static_cast<qulonglong>(stats.cycles))
            .arg(static_cast<qulonglong>(stats.retired))
            .arg(stats.ipc(), 0, 'f', 3)
            .arg(static_cast<qulonglong>(stats.stalls))
            .arg(static_cast<qulonglong>(stats.flushed))
        );
}
