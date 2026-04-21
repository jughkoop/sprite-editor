#include "model.h"
#include <QJsonDocument>
#include <QFile>

/*
    @Date: 03/30/2026
    @Description: Implementation for the model.
    @Verified By: Brian Keller, Umar Giravi
*/

Model::Model(QObject *parent)
    : QObject{parent}, sprite(32, 32)
{}

void Model::displayAnimationFrame(int index)
{
    if (index < 0 || (size_t)index >= sprite.frameCount())
        return;

    emit animationFrameChanged(*sprite.getFrame(index));
}

void Model::createNewSprite(int width, int height)
{
    sprite = Sprite(width, height);
    currentFrameIndex = 0;
    refreshFrames();
}

void Model::editPixel(int x, int y)
{
    if(!sprite.getFrame(currentFrameIndex)->valid(x, y)){
        return;
    }

    // Edit canvas with active tool
    switch(activeTool){
    case Draw:
        toolsManager.draw(*sprite.getFrame(currentFrameIndex), x, y, currentColor);
        break;
    case Erase:
        toolsManager.erase(*sprite.getFrame(currentFrameIndex), x, y);
        break;
    case EyeDropper:
    {
        QColor pixelColor = toolsManager.eyeDropper(*sprite.getFrame(currentFrameIndex), x, y);
        // Do not update current color if pixel is fully transparent
        if(pixelColor.alpha() != 0)
        {
            currentColor = pixelColor;
            emit currentColorUpdated(currentColor);
        }
        selectTool(1);
        break;
    }
    case BucketFill:
        toolsManager.bucketFill(*sprite.getFrame(currentFrameIndex), x, y, currentColor);
        break;
    }

    // Update view based on changes
    emit canvasChanged(*sprite.getFrame(currentFrameIndex));
    emit framesUpdated(sprite.getFrames(), sprite.frameCount() == sprite.getMaxFrames(), sprite.frameCount() <= 1);
}

void Model::selectTool(int toolID){
    // Mapping of ID to tool type
    switch(toolID){
    case 1:
        activeTool = Draw;
        break;
    case 2:
        activeTool = Erase;
        break;
    case 3:
        activeTool = EyeDropper;
        break;
    case 4:
        activeTool = BucketFill;
        break;
    }
}

void Model::setCurrentFrame(int frameIndex)
{
    if (frameIndex < 0 || (size_t)frameIndex >= sprite.frameCount())
        return;

    currentFrameIndex = frameIndex;

    updateOnionFrames();

    emit canvasChanged(*sprite.getFrame(currentFrameIndex));
}

void Model::addFrame()
{
    if (sprite.frameCount() == sprite.getMaxFrames()) return; // do nothing if we've already added maxFrames

    QImage* currentFrame = sprite.getFrame(currentFrameIndex);
    sprite.addFrame(currentFrame);

    // Set the current frame to the added frame
    if ((size_t)currentFrameIndex >= sprite.frameCount())
        setCurrentFrame(0);
    else {setCurrentFrame(currentFrameIndex + 1);}

    emit framesUpdated(sprite.getFrames(), (sprite.frameCount() == sprite.getMaxFrames()), false); // hard false because we will never hit min after adding
}

void Model::removeFrame()
{
    if(sprite.frameCount() <= 1) return; // Don't remove if we're on the last frame

    QImage* currentFrame = sprite.getFrame(currentFrameIndex);
    sprite.removeFrame(currentFrame);

    // Set the current frame to the previous frame if we removed the last one
    if ((size_t)currentFrameIndex >= sprite.frameCount())
        setCurrentFrame(sprite.frameCount() - 1);
    else
        setCurrentFrame(currentFrameIndex);

    emit framesUpdated(sprite.getFrames(), false, sprite.frameCount() <= 1);
}

void Model::setCurrentColor(QColor color)
{
    currentColor = color;
}

void Model::saveFile(QString fileName)
{
    QJsonObject spriteJSONObject = sprite.serialize();
    QJsonDocument JSONDoc(spriteJSONObject);

    // write json to file
    QFile file(fileName);
    if(file.open(QIODevice::WriteOnly | QIODevice::Text)){
        file.write(JSONDoc.toJson(QJsonDocument::Indented));
        file.close();
    }
}

void Model::loadFile(QString filePath)
{
    QByteArray JSONData;

    QFile file(filePath);
    if(file.open(QIODevice::ReadOnly | QIODevice::Text)){
        JSONData = file.readAll();
        file.close();
    }

    QJsonDocument doc = QJsonDocument::fromJson(JSONData);
    if (doc.isNull() || !doc.isObject()) {
        return;
    }

    sprite = Sprite(doc.object());
    currentFrameIndex = 0;
    refreshFrames();
    emit canvasChanged(*sprite.getFrame(currentFrameIndex));
}

void Model::toggleOnionLayering()
{
    onionLayeringEnabled = !onionLayeringEnabled;

    updateOnionFrames();
}

void Model::refreshFrames()
{
    emit framesUpdated(sprite.getFrames(), sprite.frameCount() == sprite.getMaxFrames(), sprite.frameCount() <= 1);
}

void Model::updateOnionFrames()
{
    int frameCount = sprite.frameCount();

    prevFrame = QImage();
    nextFrame = QImage();

    if (onionLayeringEnabled && frameCount > 1)
    {
        int prevIndex = (currentFrameIndex - 1 + frameCount) % frameCount;
        int nextIndex = (currentFrameIndex + 1) % frameCount;

        prevFrame = *sprite.getFrame(prevIndex);
        nextFrame = *sprite.getFrame(nextIndex);
    }

    emit onionFramesDisplayed(prevFrame, nextFrame);
}
