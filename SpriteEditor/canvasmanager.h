#ifndef CANVASMANAGER_H
#define CANVASMANAGER_H
/*
    @Date: 03/25/2026
    @Description: the canvas

*/
#include <QImage>
class CanvasManager
{
private: 
    /// \brief
    QImage *currentFrame;
    /// \brief
    QImage *nextFrame;
    /// \brief
    QImage *previousFrame;
public:
    /// \brief
    CanvasManager();

    /// \brief
    void editPixel();

    /// \brief
    void setFrame();

    /// \brief
    void displayOnionFrames();
};

#endif // CANVASMANAGER_H
