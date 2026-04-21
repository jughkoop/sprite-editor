#include "sprite.h"
#include <QJsonArray>

using std::to_string;

/*
    @Date: 03/30/2026
    @Description: Implementation for the Sprite class.
    @Verified By: Brian Keller, Daniel Lee
*/

Sprite::Sprite(int w, int h) : width(w), height(h)
{
    frames.push_back(makeEmptyFrame());
}

Sprite::Sprite(QJsonObject obj)
{
    frames.clear();

    width = obj["width"].toInt();
    height = obj["height"].toInt();

    QJsonArray framesJson = obj["frames"].toArray();

    for (int i = 0; i < framesJson.size(); i++)
    {
        QJsonArray frameJson = framesJson[i].toArray();

        QImage image = QImage(width, height, QImage::Format_ARGB32);
        image.fill(Qt::transparent);

        for (int j = 0; j < frameJson.size(); j++)
        {
            QJsonObject pixelJson = frameJson[j].toObject();

            int x = pixelJson["x"].toInt();
            int y = pixelJson["y"].toInt();
            int r = pixelJson["r"].toInt();
            int g = pixelJson["g"].toInt();
            int b = pixelJson["b"].toInt();
            int a = pixelJson["a"].toInt();

            QColor pixelColor(r,g,b,a);

            image.setPixelColor(x, y, pixelColor);
        }

        frames.push_back(image);
    }
}

QImage* Sprite::getFrame(int index)
{
    if(size_t(index) >= frames.size())
        return nullptr;

    return &frames[index];
}

std::vector<QImage> Sprite::getFrames(){
    return frames;
}

void Sprite::removeFrame(QImage* currentFrame)
{
    // Iterate over frames, and remove the provided argument frame if found.
    for(size_t i = 0; i < frames.size(); i++)
    {
        QImage *frame = &frames[i];
        if(currentFrame == frame)
        {
            frames.erase(frames.begin() + i);
            return;
        }
    }
}

void Sprite::addFrame(QImage* currentFrame)
{
    // Iterate over frames, find the frame to add a new frame after, and insert a new, empty frame.
    for(size_t i = 0; i < frames.size(); i++)
    {
        QImage *frame = &frames[i];
        if(currentFrame == frame)
        {
            frames.insert(frames.begin() + i + 1, makeEmptyFrame());
            return;
        }
    }
}

QJsonObject Sprite::serialize()
{
    // Convert frames vector into QJsonArray
    QJsonArray framesJson;
    for(QImage frame : frames)
    {
        // Convert each frame into a QJsonArray
        QJsonArray frameJson;
        for(int y = 0; y < height; y++)
        {
            QRgb *line = reinterpret_cast<QRgb*>(frame.scanLine(y));

            for(int x = 0; x < width; x++)
            {
                QRgb &rgba = line[x];

                if (qAlpha(rgba) == 0)
                    continue;

                QJsonObject pixelJson =
                {
                    {"x", x},
                    {"y", y},
                    {"r", qRed(rgba)},
                    {"g", qGreen(rgba)},
                    {"b", qBlue(rgba)},
                    {"a", qAlpha(rgba)}
                };

                frameJson.push_back(pixelJson);
            }
        }

        framesJson.push_back(frameJson);
    }

    QJsonObject spriteJson =
    {
        {"width", width},
        {"height", height},
        {"frames", framesJson}
    };

    return spriteJson;
}

QImage Sprite::makeEmptyFrame()
{
    QImage emptyFrame(width, height, QImage::Format_ARGB32);
    emptyFrame.fill(Qt::transparent);
    return emptyFrame;
}
