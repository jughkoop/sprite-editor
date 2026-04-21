#ifndef TOOLS_H
#define TOOLS_H

#include <QColor>
#include <QImage>

/*
    @Date: 03/30/2026
    @Description: A class of static methods that defines the behaviors of the tools of
                  the Sprite Editor.
    @Verified By: August Harvey, Brian Keller
*/
class Tools
{
public:
    Tools();

    /// \brief Implements the bucket fill feature.
    ///        Any pixel the same color as the pixel selected at the given coordinates
    ///        and has a direct connection to the selected pixel will have its color
    ///        modified to the provided color. If the provided color has an alpha value
    ///        greater than 0, the given color will overlay on top of the current color
    ///        of the modified pixels.
    /// \param image - reference to the current frame to edit
    /// \param x - x coordinate of the selected pixel
    /// \param y - y coordinate of the selected pixel
    /// \param color - the color to set pixels to
    static void bucketFill(QImage& image, int x, int y, QColor color);

    /// \brief Implements the erase feature.
    ///        The pixel selected at the given coordinates will have its
    ///        alpha value set to 0, making it fully transparent.
    /// \param image - reference to the current frame to edit
    /// \param x - x coordinate of the selected pixel
    /// \param y - y coordinate of the selected pixel
    static void erase(QImage& image, int x, int y);

    /// \brief Implements the draw feature.
    ///        The pixel selected at the given coordinates will be set
    ///        to the provided color. If the provided color has an alpha value
    ///        greater than 0, the given color will overlay on top of the current color
    ///        of the selected pixel.
    /// \param image - reference to the current frame to edit
    /// \param x - x coordinate of the selected pixel
    /// \param y - y coordinate of the selected pixel
    /// \param color - the color to set the selected pixel to
    static void draw(QImage& image, int x, int y, QColor color);

    /// \brief Implements the eye dropper feature.
    ///        Sets the current color to the color of the selected pixel at
    ///        the given coordinates.
    /// \param image - reference to the current frame to select from
    /// \param x - x coordinate of the selected pixel
    /// \param y - y coordinate of the selected pixel
    /// \return the color of the pixel the user selected
    static QColor eyeDropper(QImage& image, int x, int y);
};

#endif // TOOLS_H
