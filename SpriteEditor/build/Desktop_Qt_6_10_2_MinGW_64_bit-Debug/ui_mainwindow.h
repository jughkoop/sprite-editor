/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "canvaswidget.h"
#include "previewpane.h"

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actionSave;
    QAction *actionOpen;
    QAction *actionCreate_View;
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout;
    CanvasWidget *canvasWidget;
    QWidget *colorPicker;
    QWidget *toolBar;
    QVBoxLayout *verticalLayout;
    QToolButton *Draw;
    QToolButton *Erase;
    QToolButton *EyeDropper;
    QToolButton *Fill;
    QSpacerItem *verticalSpacer;
    QHBoxLayout *horizontalLayout_2;
    QWidget *frameSelect;
    QVBoxLayout *verticalLayout_4;
    QHBoxLayout *horizontalLayout_3;
    QVBoxLayout *verticalLayout_3;
    QSpacerItem *verticalSpacer_3;
    QCheckBox *checkBox;
    QPushButton *addFrame;
    QPushButton *deleteFrame;
    QSpacerItem *verticalSpacer_2;
    QScrollArea *scrollArea;
    QWidget *scrollAreaWidgetContents;
    QWidget *previewContainer;
    QVBoxLayout *verticalLayout_5;
    QHBoxLayout *horizontalLayout_5;
    QHBoxLayout *horizontalLayout_4;
    QComboBox *fps;
    QLabel *label_2;
    QSpacerItem *horizontalSpacer;
    QCheckBox *actualView;
    PreviewPane *previewPane;
    QSpacerItem *horizontalSpacer_2;
    QMenuBar *menubar;
    QMenu *menuFile;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1096, 875);
        MainWindow->setLayoutDirection(Qt::LayoutDirection::LeftToRight);
        MainWindow->setStyleSheet(QString::fromUtf8("#MainWindow {\n"
"	background-color: #c9c9c9;\n"
"}"));
        actionSave = new QAction(MainWindow);
        actionSave->setObjectName("actionSave");
        actionOpen = new QAction(MainWindow);
        actionOpen->setObjectName("actionOpen");
        actionCreate_View = new QAction(MainWindow);
        actionCreate_View->setObjectName("actionCreate_View");
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout_2 = new QVBoxLayout(centralwidget);
        verticalLayout_2->setSpacing(8);
        verticalLayout_2->setObjectName("verticalLayout_2");
        verticalLayout_2->setSizeConstraint(QLayout::SizeConstraint::SetDefaultConstraint);
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(0);
        horizontalLayout->setObjectName("horizontalLayout");
        canvasWidget = new CanvasWidget(centralwidget);
        canvasWidget->setObjectName("canvasWidget");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Minimum);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(canvasWidget->sizePolicy().hasHeightForWidth());
        canvasWidget->setSizePolicy(sizePolicy);
        canvasWidget->setMinimumSize(QSize(1096, 512));
        canvasWidget->setBaseSize(QSize(1018, 498));
        canvasWidget->setStyleSheet(QString::fromUtf8("#canvasWidget{\n"
"	border-top: 1px solid #4f4f4f;\n"
"	border-bottom: 1px solid #4f4f4f;\n"
"}"));
        colorPicker = new QWidget(canvasWidget);
        colorPicker->setObjectName("colorPicker");
        colorPicker->setGeometry(QRect(-40, 0, 400, 512));
        QSizePolicy sizePolicy1(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Expanding);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(colorPicker->sizePolicy().hasHeightForWidth());
        colorPicker->setSizePolicy(sizePolicy1);
        colorPicker->setMinimumSize(QSize(0, 0));
        colorPicker->setStyleSheet(QString::fromUtf8("#colorPicker {\n"
"	background-color: #989898;\n"
"	border: 1px solid #4f4f4f;\n"
"}"));

        horizontalLayout->addWidget(canvasWidget);

        toolBar = new QWidget(centralwidget);
        toolBar->setObjectName("toolBar");
        toolBar->setEnabled(true);
        QSizePolicy sizePolicy2(QSizePolicy::Policy::Preferred, QSizePolicy::Policy::Preferred);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(toolBar->sizePolicy().hasHeightForWidth());
        toolBar->setSizePolicy(sizePolicy2);
        toolBar->setMinimumSize(QSize(64, 512));
        toolBar->setMaximumSize(QSize(64, 16777215));
        toolBar->setLayoutDirection(Qt::LayoutDirection::LeftToRight);
        toolBar->setStyleSheet(QString::fromUtf8("#toolBar {\n"
"	background-color: #989898;\n"
"	border: 1px solid #4f4f4f;\n"
"}"));
        verticalLayout = new QVBoxLayout(toolBar);
        verticalLayout->setSpacing(8);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(8, 4, -1, 0);
        Draw = new QToolButton(toolBar);
        Draw->setObjectName("Draw");
        QSizePolicy sizePolicy3(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Fixed);
        sizePolicy3.setHorizontalStretch(0);
        sizePolicy3.setVerticalStretch(0);
        sizePolicy3.setHeightForWidth(Draw->sizePolicy().hasHeightForWidth());
        Draw->setSizePolicy(sizePolicy3);
        Draw->setMinimumSize(QSize(50, 50));
        Draw->setMaximumSize(QSize(48, 48));
        Draw->setLayoutDirection(Qt::LayoutDirection::LeftToRight);
        Draw->setStyleSheet(QString::fromUtf8("min-width: 48px;\n"
"min-height: 48px;\n"
"qproperty-icon: url(:/draw.png);"));
        Draw->setIconSize(QSize(32, 32));

        verticalLayout->addWidget(Draw);

        Erase = new QToolButton(toolBar);
        Erase->setObjectName("Erase");
        sizePolicy3.setHeightForWidth(Erase->sizePolicy().hasHeightForWidth());
        Erase->setSizePolicy(sizePolicy3);
        Erase->setMinimumSize(QSize(50, 50));
        Erase->setMaximumSize(QSize(48, 48));
        Erase->setStyleSheet(QString::fromUtf8("min-width: 48px;\n"
"min-height: 48px;\n"
"qproperty-icon: url(:/erase.png);"));
        Erase->setIconSize(QSize(32, 32));

        verticalLayout->addWidget(Erase);

        EyeDropper = new QToolButton(toolBar);
        EyeDropper->setObjectName("EyeDropper");
        sizePolicy3.setHeightForWidth(EyeDropper->sizePolicy().hasHeightForWidth());
        EyeDropper->setSizePolicy(sizePolicy3);
        EyeDropper->setMinimumSize(QSize(50, 50));
        EyeDropper->setMaximumSize(QSize(48, 48));
        EyeDropper->setStyleSheet(QString::fromUtf8("min-width: 48px;\n"
"min-height: 48px;\n"
"qproperty-icon: url(:/eyedropper.png);"));
        EyeDropper->setIconSize(QSize(32, 32));

        verticalLayout->addWidget(EyeDropper);

        Fill = new QToolButton(toolBar);
        Fill->setObjectName("Fill");
        sizePolicy3.setHeightForWidth(Fill->sizePolicy().hasHeightForWidth());
        Fill->setSizePolicy(sizePolicy3);
        Fill->setMinimumSize(QSize(50, 50));
        Fill->setMaximumSize(QSize(48, 48));
        Fill->setStyleSheet(QString::fromUtf8("min-width: 48px;\n"
"min-height: 48px;\n"
"qproperty-icon: url(:/bucket.png);"));
        Fill->setIconSize(QSize(32, 32));

        verticalLayout->addWidget(Fill);

        verticalSpacer = new QSpacerItem(29, 238, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Preferred);

        verticalLayout->addItem(verticalSpacer);


        horizontalLayout->addWidget(toolBar);


        verticalLayout_2->addLayout(horizontalLayout);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setSpacing(4);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        frameSelect = new QWidget(centralwidget);
        frameSelect->setObjectName("frameSelect");
        QSizePolicy sizePolicy4(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Preferred);
        sizePolicy4.setHorizontalStretch(1);
        sizePolicy4.setVerticalStretch(0);
        sizePolicy4.setHeightForWidth(frameSelect->sizePolicy().hasHeightForWidth());
        frameSelect->setSizePolicy(sizePolicy4);
        frameSelect->setMinimumSize(QSize(538, 288));
        frameSelect->setMaximumSize(QSize(16777215, 300));
        frameSelect->setStyleSheet(QString::fromUtf8("#frameSelect {\n"
"	background-color: #989898;\n"
"	border: 1px solid #4f4f4f;\n"
"}"));
        verticalLayout_4 = new QVBoxLayout(frameSelect);
        verticalLayout_4->setObjectName("verticalLayout_4");
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        verticalLayout_3 = new QVBoxLayout();
        verticalLayout_3->setObjectName("verticalLayout_3");
        verticalSpacer_3 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_3->addItem(verticalSpacer_3);

        checkBox = new QCheckBox(frameSelect);
        checkBox->setObjectName("checkBox");

        verticalLayout_3->addWidget(checkBox);

        addFrame = new QPushButton(frameSelect);
        addFrame->setObjectName("addFrame");
        addFrame->setStyleSheet(QString::fromUtf8("QPushButton:disabled { background-color: #555555; color: #999999; }"));

        verticalLayout_3->addWidget(addFrame);

        deleteFrame = new QPushButton(frameSelect);
        deleteFrame->setObjectName("deleteFrame");
        deleteFrame->setStyleSheet(QString::fromUtf8("QPushButton:disabled { background-color: #555555; color: #999999; }"));

        verticalLayout_3->addWidget(deleteFrame);

        verticalSpacer_2 = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_3->addItem(verticalSpacer_2);


        horizontalLayout_3->addLayout(verticalLayout_3);

        scrollArea = new QScrollArea(frameSelect);
        scrollArea->setObjectName("scrollArea");
        scrollArea->setMaximumSize(QSize(16777215, 200));
        scrollArea->setStyleSheet(QString::fromUtf8(""));
        scrollArea->setWidgetResizable(true);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName("scrollAreaWidgetContents");
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 430, 198));
        scrollArea->setWidget(scrollAreaWidgetContents);

        horizontalLayout_3->addWidget(scrollArea);


        verticalLayout_4->addLayout(horizontalLayout_3);


        horizontalLayout_2->addWidget(frameSelect);

        previewContainer = new QWidget(centralwidget);
        previewContainer->setObjectName("previewContainer");
        sizePolicy4.setHeightForWidth(previewContainer->sizePolicy().hasHeightForWidth());
        previewContainer->setSizePolicy(sizePolicy4);
        previewContainer->setMinimumSize(QSize(538, 288));
        previewContainer->setMaximumSize(QSize(16777215, 300));
        previewContainer->setAutoFillBackground(false);
        previewContainer->setStyleSheet(QString::fromUtf8("#previewContainer {\n"
"	background-color: #989898;\n"
"	border: 1px solid #4f4f4f;\n"
"}"));
        verticalLayout_5 = new QVBoxLayout(previewContainer);
        verticalLayout_5->setObjectName("verticalLayout_5");
        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        fps = new QComboBox(previewContainer);
        fps->setObjectName("fps");
        fps->setEditable(true);

        horizontalLayout_4->addWidget(fps);

        label_2 = new QLabel(previewContainer);
        label_2->setObjectName("label_2");

        horizontalLayout_4->addWidget(label_2);


        horizontalLayout_5->addLayout(horizontalLayout_4);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer);

        actualView = new QCheckBox(previewContainer);
        actualView->setObjectName("actualView");

        horizontalLayout_5->addWidget(actualView);


        verticalLayout_5->addLayout(horizontalLayout_5);

        previewPane = new PreviewPane(previewContainer);
        previewPane->setObjectName("previewPane");
        QSizePolicy sizePolicy5(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Preferred);
        sizePolicy5.setHorizontalStretch(0);
        sizePolicy5.setVerticalStretch(0);
        sizePolicy5.setHeightForWidth(previewPane->sizePolicy().hasHeightForWidth());
        previewPane->setSizePolicy(sizePolicy5);
        previewPane->setMinimumSize(QSize(250, 250));
        previewPane->setStyleSheet(QString::fromUtf8(""));

        verticalLayout_5->addWidget(previewPane);


        horizontalLayout_2->addWidget(previewContainer);


        verticalLayout_2->addLayout(horizontalLayout_2);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        verticalLayout_2->addItem(horizontalSpacer_2);

        verticalLayout_2->setStretch(0, 3);
        verticalLayout_2->setStretch(1, 1);
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1096, 18));
        menubar->setStyleSheet(QString::fromUtf8("background-color: #d9d9d9;"));
        menuFile = new QMenu(menubar);
        menuFile->setObjectName("menuFile");
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        menubar->addAction(menuFile->menuAction());
        menuFile->addAction(actionSave);
        menuFile->addAction(actionOpen);
        menuFile->addAction(actionCreate_View);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        actionSave->setText(QCoreApplication::translate("MainWindow", "Save", nullptr));
        actionOpen->setText(QCoreApplication::translate("MainWindow", "Open", nullptr));
        actionCreate_View->setText(QCoreApplication::translate("MainWindow", "Create New", nullptr));
        Draw->setText(QString());
        Erase->setText(QString());
        EyeDropper->setText(QString());
        Fill->setText(QCoreApplication::translate("MainWindow", "Fill", nullptr));
        checkBox->setText(QCoreApplication::translate("MainWindow", "Show onion layer", nullptr));
        addFrame->setText(QCoreApplication::translate("MainWindow", "Add frame", nullptr));
        deleteFrame->setText(QCoreApplication::translate("MainWindow", "Delete frame", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "FPS", nullptr));
        actualView->setText(QCoreApplication::translate("MainWindow", "Actual view", nullptr));
        menuFile->setTitle(QCoreApplication::translate("MainWindow", "File", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
