#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "model.h"
#include <QButtonGroup>
#include <QColor>
#include <QColorDialog>
#include <QDialog>
#include <QFileDialog>
#include <QHBoxLayout>
#include <QImage>
#include <QMainWindow>
#include <QMenuBar>
#include <QPushButton>
#include <QString>
#include <QWidget>
#include <vector>

/*
    @Date: 03/30/2026
    @Description: The View/Controller of the Sprite Editor application.
                  Has access to all the elements of the UI, exposes slots that the model connects
                  to to update the UI, and sends out signals to update the Model.
    @Verified By: Ian Smith, Daniel Lee
*/
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /// \brief Constructs a new MainWindow.
    explicit MainWindow(Model *model, QWidget *parent = nullptr);

    /// \brief Destructs the MainWindow.
    ~MainWindow() override;

public slots:
    /// \brief Sets the current color to add.
    /// \param color - the new current color
    void setCurrentColor(QColor color);

    /// \brief Updates the current frame on the canvas.
    /// \param image - the current frame that was updated
    void changeCanvas(QImage image);

    /// \brief Renders a QImage to the animation frame.
    /// \param image - the current frame to show
    void displayAnimationFrame(QImage image);

    /// \brief Displays onion layers.
    /// \param previous - the previous frame to show
    /// \param next - the subsequent frame to show
    void displayOnionImages(QImage previous, QImage next);

    /// \brief Populates the scroll area with frame thumbnails.
    /// \param frames - list of all the frames contained in the Sprite
    /// \param maxFramesReached - check if 60 frames have been added
    /// \param minFramesReached - check if only 1 frame exists
    void updateFrames(std::vector<QImage> frames, bool maxFramesReached, bool minFramesReached);

signals:
    /// \brief Sends out the mouse cursor coordinates when clicked.
    /// \param mouseX - the x coordinate of the mouse cursor
    /// \param mouseY - the y coordinate of the mouse cursor
    void pixelClicked(int mouseX, int mouseY);

    /// \brief Sends out dimensions to create a new Sprite from.
    /// \param width - width in pixels of the new Sprite
    /// \param height - height in pixels of the new Sprite
    void spriteCreated(int width, int height);

    /// \brief Sends out the index of the new current frame.
    /// \param frameIndex - the index of the new current frame.
    void currentFrameChanged(int frameIndex);

    /// \brief Notifies that a frame has been removed.
    void frameRemoved();

    /// \brief Notifies that a frame has been added.
    void frameAdded();

    /// \brief Sends out the color that has been selected by the eyedropper tool.
    /// \param color - the color selected by the eyedropper tool
    void colorPicked(QColor color);

    /// \brief Notifies that the FPS has been changed
    /// \param fps - the new FPS to display the animation at
    void fpsChanged(int fps);

    /// \brief Sends out the file name that the Sprite will be saved as.
    /// \param fileName - the name of the file
    void fileSaved(QString fileName);

    /// \brief Sends out the file path to load a Sprite from.
    /// \param filePath - the path of the file to load from
    void fileLoaded(QString filePath);

    /// \brief Notifies that the onion layering checkbox has been checked.
    void onionLayeringEnabled();

private:
    /// \brief Points to the UI.
    Ui::MainWindow *ui;

    /// \brief Points the the Model.
    Model* model;

    /// \brief Menu to select color.
    QColorDialog* colorMenu;

    /// \brief Maximum allowed sprite dimension (width or height).
    int maxSpriteSize = 128;

    /// \brief Sets up the connections between Model and View.
    void makeConnections();

    /// \brief Sets up the color selection pane.
    void setupColorDialog();

};

#endif // MAINWINDOW_H
