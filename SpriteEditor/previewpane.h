#ifndef PREVIEWPANE_H
#define PREVIEWPANE_H

#include <QWidget>
#include <QImage>
#include <QTimer>

/*
    @Date: 03/30/2026
    @Description: A custom QWidget that displays the sprite's frames
                  in an animation at a determined FPS. The animation can be displayed
                  at either a scaled size, or its true 1:1 size.
    @Verified By: Daniel Lee
*/
class PreviewPane : public QWidget
{
    Q_OBJECT
private:
    /// \brief The FPS to display the animation with.
    int fps = 10;
    /// \brief True if the user wants to see actual 1:1 view, false if they want to see scaled view.
    bool actualView = false;
    /// \brief The current frame being displayed in the preview pane.
    QImage currentFrame;
    /// \brief The index of the current frame.
    int currentFrameIndex = 0;
    /// \brief The number of frames to display.
    int frameCount = 1;
    /// \brief Timer used to update the frames at a set FPS.
    QTimer* timer;
    /// \brief Rectangle that contains the frame to draw.
    QRectF previewRect;

public:
    /// \brief Constructs a new PreviewPane.
    explicit PreviewPane(QWidget *parent = nullptr); // Prevent compilation issues with explicit

    /// \brief Sets the FPS to display the animation.
    /// \param fps - the new FPS value to set
    void setFPS(int fps);

    /// \brief Toggles whether the animation is displayed at a scale or actual 1:1 view.
    /// \param actualView - true if animation should be displayed at 1:1 view,
    ///                     false if animation should be displayed at scaled view
    void setActualView(bool actualView);

    /// \brief Overrides paintEvent to draw the animation display.
    void paintEvent(QPaintEvent *event) override;

    /// \brief Sets the current frame to display for the animation.
    /// \param image - the current image to display
    void setAnimationFrame(QImage image);

    /// \brief Sets the amount of frames to display.
    /// \param count - the number of frames to be shown
    void setFrameCount(int count);
signals:
    /// \brief Sends out the index of the next frame to display.
    /// \param index - the index of the next frame to display
    void nextFrameRequested(int index);

};

#endif // PREVIEWPANE_H
