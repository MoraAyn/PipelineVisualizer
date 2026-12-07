#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QFileDialog>
#include <QFile>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QStatusBar>
#include <QPushButton>

#include <sstream>
#include <stdexcept>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    ui = new Ui::MainWindow;
    ui->setupUi(this);

    setWindowTitle("Визуализатор конвейера процессора");
    resize(1000, 600);

    // Добавляем визуализатор в окно
    visualizer = new Visualizer(ui->visualizerWidget);

    QVBoxLayout* layout =
        new QVBoxLayout(ui->visualizerWidget);

    layout->addWidget(visualizer);

    // Создаём таймер (один такт каждые 500 мс)
    timer = new QTimer(this);
    timer->setInterval(500);

    // Подключаем кнопки
    connect(ui->loadButton, &QPushButton::clicked,
            this, &MainWindow::loadProgram);

    connect(ui->stepButton, &QPushButton::clicked,
            this, &MainWindow::stepProgram);

    connect(ui->runButton, &QPushButton::clicked,
            this, &MainWindow::runProgram);

    connect(ui->resetButton, &QPushButton::clicked,
            this, &MainWindow::resetProgram);

    // Подключаем таймер
    connect(timer, &QTimer::timeout,
            this, &MainWindow::stepProgram);

    visualizer->refresh(cpu);
    updateButtons();

    statusBar()->showMessage("Загрузите программу");
}

MainWindow::~MainWindow()
{
    delete ui;
}

// Загрузка TXT-файла
void MainWindow::loadProgram()
{
    stopProgram();

    QString path = QFileDialog::getOpenFileName(
        this, "Выберите программу", "",
        "Текстовые файлы (*.txt)");

    if (path.isEmpty())
        return;

    try {
        QFile file(path);

        if (!file.open(QIODevice::ReadOnly))
            throw std::runtime_error("Cannot open file");

        std::istringstream input(
            file.readAll().toStdString());

        cpu.load(ProgramLoader::load(input));

        visualizer->refresh(cpu);
        updateButtons();

        statusBar()->showMessage("Программа загружена");
    }
    catch (const std::exception& e) {
        QMessageBox::warning(
            this, "Ошибка загрузки",
            QString::fromUtf8(e.what()));
    }
}

// Выполнение одного такта
void MainWindow::stepProgram()
{
    if (cpu.isFinished()) {
        stopProgram();
        return;
    }

    try {
        cpu.step();
        visualizer->refresh(cpu);

        if (cpu.isFinished()) {
            stopProgram();

            statusBar()->showMessage(
                "Выполнение завершено");
        }

        updateButtons();
    }
    catch (const std::exception& e) {
        stopProgram();

        cpu.reset();
        visualizer->refresh(cpu);
        updateButtons();

        QMessageBox::warning(
            this, "Ошибка выполнения",
            QString::fromUtf8(e.what()));
    }
}

// Автоматический запуск или пауза
void MainWindow::runProgram()
{
    if (timer->isActive()) {
        stopProgram();
        statusBar()->showMessage("Пауза");
    }
    else if (!cpu.isFinished()) {
        timer->start();
        ui->runButton->setText("Пауза");

        statusBar()->showMessage("Выполнение программы");

        updateButtons();
    }
}

// Остановка таймера
void MainWindow::stopProgram()
{
    timer->stop();
    ui->runButton->setText("Запуск");

    updateButtons();
}

// Сброс процессора
void MainWindow::resetProgram()
{
    stopProgram();

    cpu.reset();
    visualizer->refresh(cpu);

    updateButtons();

    statusBar()->showMessage("Процессор сброшен");
}

// Управление доступностью кнопок
void MainWindow::updateButtons()
{
    bool canRun = cpu.isLoaded() && !cpu.isFinished();

    ui->stepButton->setEnabled(
        canRun && !timer->isActive());

    ui->runButton->setEnabled(canRun);

    ui->resetButton->setEnabled(cpu.isLoaded());
}
