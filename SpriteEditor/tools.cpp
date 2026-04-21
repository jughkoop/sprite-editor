#include "tools.h"
#include <QStack>
#include <QPainter>

/*
    @Date: 03/30/2026
    @Description: Implementation for the tools class
    @Verified By: Brian Keller, August Harvey
*/

Tools::Tools() {}

void Tools::bucketFill(QImage& image, int x, int y, QColor color)
{
    QRgb targetRgb = image.pixel(x, y);
    QRgb fillRgb   = color.rgba();

    if (targetRgb == fillRgb){
        return;
    }

    QStack<QPoint> stack;
    stack.push(QPoint(x, y));

    while (!stack.isEmpty()){
        QPoint point = stack.pop();
        int pointX = point.x(), pointY = point.y();

        if (!image.valid(pointX, pointY) || image.pixel(pointX, pointY) != targetRgb){
            continue;
        }

        image.setPixel(pointX, pointY, fillRgb);

        stack.push(QPoint(pointX + 1, pointY));
        stack.push(QPoint(pointX - 1, pointY));
        stack.push(QPoint(pointX, pointY + 1));
        stack.push(QPoint(pointX, pointY - 1));
    }
}

void Tools::erase(QImage& image, int x, int y)
{
    image.setPixelColor(x, y, Qt::transparent);
}

void Tools::draw(QImage& image, int x, int y, QColor color)
{
    QPainter painter(&image);
    painter.fillRect(QRect(x, y, 1, 1), color);
}

QColor Tools::eyeDropper(QImage& image, int x, int y)
{
    return image.pixelColor(x, y);
}
