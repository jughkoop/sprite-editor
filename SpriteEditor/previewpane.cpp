#include "previewpane.h"
#include <QPainter>
#include <QPoint>

/*
    @Date: 03/30/2026
    @Description: Implementation for the previewPane class
    @Verified By: Umar Giravi
*/

PreviewPane::PreviewPane(QWidget *parent)
    : QWidget{parent}
{
    // Set up Timer to loop through animation
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, [this]()
    {
        currentFrameIndex = (currentFrameIndex + 1) % frameCount;
        emit nextFrameRequested(currentFrameIndex);
    });
}

void PreviewPane::setFPS(int fps)
{
    if (fps <= 0)
    {
        return;
    }

    this->fps = fps;

    // Update timer based on new fps
    timer->start(1000 / fps);
}

void PreviewPane::setFrameCount(int count)
{
    if (count <= 0)
    {
        return;
    }

    frameCount = count;

    if (currentFrameIndex >= frameCount)
    {
        currentFrameIndex = 0;
    }
}

void PreviewPane::setActualView(bool actualView)
{
    this->actualView = actualView;
    update();
}

void PreviewPane::setAnimationFrame(QImage image)
{
    currentFrame = image;
    update();
}

void PreviewPane::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);

    const int padding = 8;
    double availW = width() - 2 * padding;
    double availH = height() - 2 * padding;
    const int spriteW = currentFrame.width();
    const int spriteH = currentFrame.height();
    double cellSize = (actualView) ? 1.0 : qMin(availW / spriteW, availH / spriteH);
    
    if (cellSize < 1.0) 
    {
        cellSize = 1.0;
    }

    // Center the draw area inside the widget.
    double drawW = cellSize * spriteW;
    double drawH = cellSize * spriteH;
    double originX = (width() - drawW) / 2.0;
    double originY = (height() - drawH) / 2.0;
    previewRect = QRectF(originX, originY, drawW, drawH);

    // Draw checkerboard background one cell at a time using floating point rects.
    if (actualView) // Keep checkerboard background same as default sprite size
    {
        originX = (width() - availH) / 2.0;
        originY = (height() - availH) / 2.0;
        cellSize = availH / 32;
        for (int row = 0; row < 32; row++)
        {
            for (int col = 0; col < 32; col++)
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
    }
    else
    {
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
    }

    painter.drawImage(previewRect, currentFrame);
}
