#ifndef CANVASWIDGET_H
#define CANVASWIDGET_H
#include "qwidget.h"
#include <QRectF>

/*
    @Date: 03/30/2026
    @Description: A custom QWidget that allows painting a QImage and easily determines
        which pixel the user has clicked on and also what pixel they are modifying when clicking and dragging.
    @Verified By: Ian Smith, Daniel Lee
*/
class CanvasWidget : public QWidget {
    Q_OBJECT

    /// \brief Reference of the image contained in this canvas widget
    QImage currentImage;

    /// \brief The width and height of the sprite
    int spriteW = 1, spriteH = 1;
public:
    /// \brief Constructs a new CanvasWidget.
    CanvasWidget(QWidget *parent = nullptr);

    /// \brief Sets the image to be displayed on the canvas.
    /// \param image to be displayed in the canvas
    void setImage(QImage image);

    /// \brief Sets the size of individual sprites (for grid display).
    /// \param w width of the sprite
    /// \param h height of the sprite
    void setSpriteSize(int w, int h);

    /// \brief Updates variables (onionPrev and onionNext) storing next and previous frames for onion skinning.
    /// \param previous instance of the previous frame in the sprite
    /// \param next insatnce of the next frame in the sprite
    void setOnionImages(QImage previous, QImage next);


protected:
    /// \brief Overrides paintEvent to draw the image and optional grid lines.
    void paintEvent(QPaintEvent *event) override;

    /// \brief Overrides mouse events to emit pixelClicked signal with the coordinates of the clicked pixel.
    void mousePressEvent(QMouseEvent *event) override;

    /// \brief Overrides mouseMoveEvent to emit pixelClicked signal while dragging.
    void mouseMoveEvent(QMouseEvent *event) override;

private:
    /// \brief Maps coordinates of the mouse cursor to the associated coordinates on the sprite.
    /// \param mouseX - x coordinate of mouse cursor
    /// \param mouseY - y coordinate of mouse cursor
    /// \param spriteW - width of sprite
    /// \param spriteH - height of sprite
    /// \param canvasW - width of canvas
    /// \param canvasH - height of canvas
    /// \param spriteX - matching x coordinate on sprite
    /// \param spriteY - matching y coordinate on sprite
    void getSpriteCoordinates(int mouseX, int mouseY, int spriteW, int spriteH, int canvasW, int canvasH, int &spriteX, int &spriteY);

    /// \brief Reference of the previous frame relative
    ///        to the current frame.
    QImage onionPrev;

    /// \brief Reference of the subsequent frame relative
    ///        to the current frame.
    QImage onionNext;

    /// \brief The area to draw the canvas on.
    QRectF drawRect;

signals:
    /// \brief Sends out the coordinates of the pixel clicked.
    /// \param x - x coordinate of pixel clicked
    /// \param y - y coordinate of pixel clicked
    void pixelClicked(int x, int y);
};

#endif // CANVASWIDGET_H
