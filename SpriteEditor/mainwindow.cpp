#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QCheckBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QIcon>
#include <QPixmap>
#include <QScrollBar>
#include <QSpinBox>
#include <QVBoxLayout>
#include <QPainter>

/*
    @Date: 03/30/2026
    @Description: Implementation for the view.
    @Verified By: August Harvey, Daniel Lee, Ian Smith
*/

MainWindow::MainWindow(Model *model, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , model(model)
{
    ui->setupUi(this);
    setupColorDialog();
    makeConnections();
    emit currentFrameChanged(0);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::makeConnections()
{
    connect(this, &MainWindow::pixelClicked, model, &Model::editPixel);
    connect(this, &MainWindow::spriteCreated, model, &Model::createNewSprite);
    connect(this, &MainWindow::currentFrameChanged, model, &Model::setCurrentFrame);
    connect(colorMenu, &QColorDialog::currentColorChanged, model, &Model::setCurrentColor);


    // Update view based on selections/edits
    connect(model, &Model::onionFramesDisplayed, this, &MainWindow::displayOnionImages);
    connect(model, &Model::animationFrameChanged, this, &MainWindow::displayAnimationFrame);
    connect(model, &Model::canvasChanged, this, &MainWindow::changeCanvas);
    connect(model, &Model::currentColorUpdated, this, &MainWindow::setCurrentColor);
    connect(model, &Model::framesUpdated, this, &MainWindow::updateFrames);
    connect(model, &Model::canvasChanged, this, &MainWindow::changeCanvas);

    // Canvas/editor connections
    connect(ui->previewPane, &PreviewPane::nextFrameRequested, model, &Model::displayAnimationFrame);
    connect(ui->addFrame, &QPushButton::clicked, model, &Model::addFrame);
    connect(ui->deleteFrame, &QPushButton::clicked, model, &Model::removeFrame);
    connect(ui->checkBox, &QCheckBox::checkStateChanged, model, &Model::toggleOnionLayering);
    connect(ui->canvasWidget, &CanvasWidget::pixelClicked, this, &MainWindow::pixelClicked);
    // Toolbar connections
    connect(ui->Draw, &QPushButton::clicked, model, [this]{model->selectTool(1);});
    connect(ui->Erase, &QPushButton::clicked, model, [this]{model->selectTool(2);});
    connect(ui->EyeDropper, &QPushButton::clicked, model, [this]{model->selectTool(3);});
    connect(ui->Fill, &QPushButton::clicked, model, [this]{model->selectTool(4);});

    // Populate FPS combo box and connect to preview pane
    for (int val : {1, 2, 5, 10, 15, 24, 30, 40, 60})
        ui->fps->addItem(QString::number(val));
    connect(ui->fps, &QComboBox::currentTextChanged, this, [this](const QString &text)
    {
        ui->previewPane->setFPS(text.toInt());
    });

    // Lambda for saving project file.
    connect(ui->actionSave, &QAction::triggered, this,
            [this]{model->saveFile(QFileDialog::getSaveFileName(this, tr("Save File"), "",
                    tr("Sprite Files (*.ssp)")));});

    // Lambda for opening project file.
    connect(ui->actionOpen, &QAction::triggered, this,
            [this]{model->loadFile(QFileDialog::getOpenFileName(this, tr("Open SSP File"), "",
                    tr("SSP Files (*ssp);;All Files (*)")));});

    // Lambda for creating new sprite project.
    connect(ui->actionCreate_View, &QAction::triggered, this, [this]
    {
        QDialog dialog(this);
        dialog.setWindowTitle(tr("Create View"));

        auto *mainLayout = new QVBoxLayout(&dialog);
        auto *formLayout = new QFormLayout();

        auto *widthInput = new QSpinBox(&dialog);
        widthInput->setRange(1, 128);
        widthInput->setValue(32);

        auto *heightInput = new QSpinBox(&dialog);
        heightInput->setRange(1, 128);
        heightInput->setValue(32);

        formLayout->addRow(tr("Width:"), widthInput);
        formLayout->addRow(tr("Height:"), heightInput);
        mainLayout->addLayout(formLayout);

        auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
        mainLayout->addWidget(buttons);

        connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
        connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

        if (dialog.exec() == QDialog::Accepted)
        {
            emit spriteCreated(std::min(widthInput->value(), 128), std::min(heightInput->value(), 128));
            emit currentFrameChanged(0);
        }
    });

    // Connect actual view checkbox to preview pane
    connect(ui->actualView, &QCheckBox::toggled, ui->previewPane, &PreviewPane::setActualView);

    model->refreshFrames();
    // Start animation at default FPS
    ui->previewPane->setFPS(1);
}

void MainWindow::setupColorDialog()
{
    colorMenu = new QColorDialog(ui->colorPicker);
    colorMenu->setWindowFlags(Qt::Widget);
    colorMenu->setOption(QColorDialog::ShowAlphaChannel, true);
    colorMenu->setOption(QColorDialog::NoEyeDropperButton, true);
    colorMenu->setOption(QColorDialog::NoButtons, true);
    colorMenu->move(-200, 30);
    colorMenu->setCurrentColor(QColor(0, 0, 0));
    colorMenu->show();
}

void MainWindow::setCurrentColor(QColor color)
{
    colorMenu->setCurrentColor(color);
}

void MainWindow::changeCanvas(QImage image)
{
    ui->canvasWidget->setImage(image);
}

void MainWindow::displayAnimationFrame(QImage image)
{
    ui->previewPane->setAnimationFrame(image);
}

void MainWindow::displayOnionImages(QImage previous, QImage next)
{
    ui->canvasWidget->setOnionImages(previous, next);
}

void MainWindow::updateFrames(std::vector<QImage> frames, bool maxFramesReached, bool minFramesReached)
{
    QWidget* container = ui->scrollAreaWidgetContents;

    // Remove all existing children
    if (QLayout* old = container->layout())
    {
        QLayoutItem* item;
        while ((item = old->takeAt(0)) != nullptr)
        {
            delete item->widget();
            delete item;
        }
        delete old;
    }

    QHBoxLayout* layout = new QHBoxLayout(container);
    layout->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    layout->setContentsMargins(4, 4, 4, 4);
    layout->setSpacing(4);

    // Loop over all frames and update frame preview.
    const double spriteW = frames[0].width();
    const double spriteH = frames[0].height();
    for (int i = 0; i < (int)frames.size(); i++)
    {
        QPushButton* btn = new QPushButton(container);
        btn->setFixedSize(128, 128);
        btn->setFlat(true);

        // Draw checkerboard background
        QPixmap pixmap(128, 128);
        QPainter painter(&pixmap);
        // Background color if sprite is not square
        painter.fillRect(QRect(0, 0, 128, 128), QColor(152, 152, 152));

        double cellSize = qMin(128 / spriteW, 128 / spriteH);
        if (cellSize < 1.0) cellSize = 1.0;

        // Make sure sprite is centered if not square, otherwise origin is (0, 0)
        double originX = (spriteW < spriteH) ? (pixmap.width() - (cellSize * spriteW)) / 2.0 : 0;
        double originY = (spriteH < spriteW) ? (pixmap.height() - (cellSize * spriteH)) / 2.0 : 0;

        // Draw checkerboard background one cell at a time using floating point rects.
        for (int row = 0; row < spriteH; row++)
        {
            for (int col = 0; col < spriteW; col++)
            {
                bool isEven = (col + row) % 2 == 0;
                QColor color = isEven ? QColor(230, 230, 230) : QColor(180, 180, 180);
                double x1 = originX + col * cellSize;
                double y1 = originY + row * cellSize;
                double x2 = originX + (col + 1) * cellSize;
                double y2 = originY + (row + 1) * cellSize;
                painter.fillRect(QRectF(x1, y1, x2 - x1, y2 - y1), color);
            }
        }

        // https://doc.qt.io/qt-6/qpixmap.html#fromImage very helpful resource on how to do this conversion.
        QPixmap spritePixmap = QPixmap::fromImage(frames[i]).scaled(128, 128, Qt::KeepAspectRatio, Qt::FastTransformation);

        // Add sprite on top of background
        painter.drawPixmap(originX, originY, spritePixmap);

        // Add frame number to pixmap
        QRect frameNumRect(0, 0, 12, 12);
        painter.fillRect(frameNumRect, QColor(79, 79, 79));
        painter.setPen(Qt::white);
        painter.drawText(frameNumRect, Qt::AlignCenter, QString::number(i));
        painter.end();

        btn->setIcon(QIcon(pixmap));
        // Leave room for border to show
        btn->setIconSize(QSize(127, 127));
        btn->setStyleSheet(
            "QPushButton {border: 1px solid #4f4f4f; padding: 2px;} "
            "QPushButton:hover {border: 1px solid #bababa;}"
        );
        connect(btn, &QPushButton::clicked, this, [this, i]{emit currentFrameChanged(i);});
        layout->addWidget(btn);
    }

    ui->previewPane->setFrameCount(frames.size());
    ui->addFrame->setEnabled(!maxFramesReached);
    ui->deleteFrame->setEnabled(!minFramesReached);
}
