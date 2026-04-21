#ifndef SPRITE_H
#define SPRITE_H

#include <QImage>
#include <QJsonObject>

/*
    @Date: 03/30/2026
    @Description: Defines a sprite for our Sprite Editor. A Sprite is a collection of QImages.
                  A Sprite can have up to a total of 60 frames, and can have a maximum width
                  and height of 128 pixels.
    @Verified By: Daniel Lee, Brian Keller
*/
class Sprite
{
private:
    /// \brief The list of frames in this sprite, which when played in a loop constitute the animation of the sprite.
    std::vector<QImage> frames;

    /// \brief The widith of all frames in this sprite.
    int width;

    /// \brief The height of all frames in this sprite.
    int height;

    /// \brief The maximum number of frames allowed.
    size_t maxFrames = 60;

    /// \brief Returns a new, independent, empty/transparent QImage of a standardized format.
    /// \return a new, empty QImage to add to frames list.
    QImage makeEmptyFrame();
    
public:
    /// \brief Returns the maximum number of frames allowed.
    /// \return the maximum number of frames
    size_t getMaxFrames() const { return maxFrames; }

    /// \brief Constructs an emptry sprite, with 1 frame and the provdided width and height.
    /// \param w - the width of the sprite's frames
    /// \param h - the height of the sprite's frames
    Sprite(int w, int h);

    /// \brief Constructs a Sprite from its serialized JSON form.
    /// \param obj - standardized QJsonOBject that contains all relevent data to reconstruct a saved Sprite.
    Sprite(QJsonObject obj);

    /// \brief Returns the number of frames in this sprite.
    /// \returns the number of frames
    size_t frameCount() const {return frames.size();}

    /// \brief Returns a frame at the provided index.
    /// \param index - the index of the frame to return from the frames list
    /// \return a pointer to the QImage located at the provided index
    QImage* getFrame(int index);

    /// \brief Returns a list of all of the frames.
    /// \return a list of all frames in the sprite
    std::vector<QImage> getFrames();

    /// \brief Removes the provided frame from the frames list.
    /// \param currentFrame - the frame to remove from the frames list
    void removeFrame(QImage* currentFrame);

    /// \brief Adds a new frame after the provided frame.
    /// \param currentFrame - the frame in the frames list to insert a new frame after
    void addFrame(QImage* currentFrame);

    /// \brief Constructs and returns all data in this sprite object in serialized JSON form.
    /// \return a QJsonObject containing all this Sprite's data
    QJsonObject serialize();
};

#endif // SPRITE_H
