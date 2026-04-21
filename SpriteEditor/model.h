#ifndef MODEL_H
#define MODEL_H

#include "sprite.h"
#include "tools.h"
#include <QColor>
#include <QImage>
#include <QObject>
#include <QString>
#include <QStack>
#include <QTimer>

/*
    @Date: 03/30/2026
    @Description: Model is the application's data layer. It owns the Sprite being
        edited and all editor state (active tool, current color, current frame, onion skinning).
        It exposes slots that the view connects to for user actions, and emits singals whenever
        state changes so the view can update itself.
    @Verified By: Brian Keller, Umar Giravi
*/
class Model : public QObject
{
    Q_OBJECT

private:
    /// \brief Enumerates the avilable pixel-editing tools.
    enum Tool {
        Draw,
        Erase,
        EyeDropper,
        BucketFill
    };
    /// \brief The sprite being edited, containing all frames and dimensions.
    Sprite sprite;

    /// \brief Provides the stateless pixel-editing operations.
    Tools toolsManager;

    /// \brief The currently active editing tool.
    Tool activeTool = Draw;

    /// \brief The color that draw and bucket-fill operations will use.
    QColor currentColor = Qt::black;

    /// \brief Whether onion layering is currently enabled
    bool onionLayeringEnabled = false;

    /// \brief The index of the frame currently being edited.
    int currentFrameIndex = 0;

    /// \brief The frame before the current one, used for onion layering.
    QImage prevFrame;

    /// \brief The frame after the current one, used for onion layering.
    QImage nextFrame;

    /// \brief Recomputes prevFrame and nextFrame and emits onionFramesDisplayed.
    void updateOnionFrames();
public:
    /// \brief Constructs the Model and initializes a default 32x32 sprite.
    explicit Model(QObject *parent = nullptr);

    /// \brief Emits animationFrameChanged for the frame at the given index.
    /// \param index - the index of the frame to display
    void displayAnimationFrame(int index);

public slots:
    /// \brief Replaces the current sprite with a new blank one at the given dimensions.
    /// \param width - width of the new sprite in pixels
    /// \param height - height of the new sprite in pixels
    void createNewSprite(int width, int height);

    /// \brief Applies the active tool to the pixel at (mouseX, mouseY) on the current frame.
    /// \param x - the x sprite-coordinate of the pixel to edit
    /// \param y - the y sprite-coordinate of the pixel to edit
    void editPixel(int x, int y);

    /// \brief Changes the active tool.
    /// \param toolID - 1=Draw, 2=Erase, 3=EyeDropper, 4=BucketFill
    void selectTool(int toolID);

    /// \brief Sets the current frame to the given index and updates onion layering frames.
    /// \param frameIndex - the index of the frame to switch to
    void setCurrentFrame(int frameIndex);

    /// \brief Inserts a new empty frame after the current one.
    void addFrame();

    /// \brief Removes the current frame, if more than one frame exist.
    void removeFrame();

    /// \brief Updates the active drawing color.
    /// \param color - the new color to draw with
    void setCurrentColor(QColor color);

    /// \brief Serializes the sprite to JSON and writes it to the given file path.
    /// \param fileName - the destination file path
    void saveFile(QString fileName);

    /// \brief Reads a JSON sprite file from disk and replaces the current sprite.
    /// \param filePath - the source file path
    void loadFile(QString filePath);

    /// \brief Toggles onion layering on or off and refreshes the onion frames.
    void toggleOnionLayering();

    /// \brief Emits framesUpdated with the current frame list
    void refreshFrames();

signals:
    /// \brief Emitted whenever the current frame's pixel data changes.
    /// \param image - the updated frame image
    void canvasChanged(QImage image);

    /// \brief Emitted to send a specific frame to the preview pane during animation.
    /// \param image - the frame image to display
    void animationFrameChanged(QImage image);

    /// \brief Emitted when the onion layering frames change, providing the adjacent frames.
    /// \param previous - the frame before the current one
    /// \param next - the frame after the current one
    void onionFramesDisplayed(QImage previous, QImage next);

    /// \brief Emitted whenever the number of frames is altered.
    /// \param frames - list of all the frames contained in the Sprite
    /// \param maxFramesReached - check if 60 frames have been added
    /// \param minFramesReached - check if only 1 frame exists
    void framesUpdated(std::vector<QImage> frames, bool maxFramesReached, bool minFramesReached);

    /// \brief Emitted when the active color changes.
    /// \param color - the new active color
    void currentColorUpdated(QColor color);
};

#endif // MODEL_H
