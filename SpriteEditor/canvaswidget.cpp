#include "canvaswidget.h"
#include <QPainter>
#include <QMouseEvent>

/*
    @Date: 03/30/2026
    @Description: Implementation for the CanvasWidget class.
    @Verified By: Ian Smith, Daniel Lee
*/

CanvasWidget::CanvasWidget(QWidget *parent) : QWidget(parent) {}

void CanvasWidget::setImage(QImage image)
{
    currentImage = image;
    spriteW = image.width();
    spriteH = image.height();
    update();
}

void CanvasWidget::setOnionImages(QImage previous, QImage next)
{
    onionPrev = previous;
    onionNext = next;
    update();
}

void CanvasWidget::setSpriteSize(int w, int h)
{
    spriteW = w;
    spriteH = h;
    update();
}

void CanvasWidget::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);

    const int padding = 8;
    double availW = width() - width() / 2.3 - (2 * padding);
    double availH = height() - (2 * padding);
    double cellSize = qMin(availW / spriteW, availH / spriteH);
    if (cellSize < 1.0) cellSize = 1.0;

    // Center the draw area inside the widget.
    double drawW = cellSize * spriteW;
    double drawH = cellSize * spriteH;
    double originX = (width() + width() / 2.75 - drawW) / 2.0;
    double originY = (height() - drawH) / 2.0;
    drawRect = QRectF(originX, originY, drawW, drawH);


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

    // Show onion skinning if toggled
    if (!onionPrev.isNull())
    {
        painter.setOpacity(0.3);
        painter.drawImage(drawRect, onionPrev);
    }
    if (!onionNext.isNull())
    {
        painter.setOpacity(0.2);
        painter.drawImage(drawRect, onionNext);
    }
    painter.setOpacity(1.0);

    if (!currentImage.isNull())
        painter.drawImage(drawRect, currentImage);
}

void CanvasWidget::getSpriteCoordinates(int mouseX, int mouseY, int spriteW, int spriteH, int canvasW, int canvasH, int &spriteX, int &spriteY)
{
    // Calculate the size of each pixel in the canvas
    double pixelWidth = static_cast<double>(canvasW) / spriteW;
    double pixelHeight = static_cast<double>(canvasH) / spriteH;

    // Convert mouse coordinates to sprite coordinates
    spriteX = static_cast<int>(mouseX / pixelWidth);
    spriteY = static_cast<int>(mouseY / pixelHeight);
}

void CanvasWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
    {
        int x, y;
        // Subtract drawRect origin so coordinates are relative to the drawn sprite area.
        getSpriteCoordinates(event->position().x() - drawRect.x(), event->position().y() - drawRect.y(),
                             spriteW, spriteH, drawRect.width(), drawRect.height(), x, y);
        if (x >= 0 && x < spriteW && y >= 0 && y < spriteH)
            emit pixelClicked(x, y);
    }
}

void CanvasWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (event->buttons() & Qt::LeftButton)
    {
        int x, y;
        // Subtract drawRect origin so coordinates are relative to the drawn sprite area.
        getSpriteCoordinates(event->position().x() - drawRect.x(), event->position().y() - drawRect.y(),
                             spriteW, spriteH, drawRect.width(), drawRect.height(), x, y);
        if (x >= 0 && x < spriteW && y >= 0 && y < spriteH)
            emit pixelClicked(x, y);
    }
}
