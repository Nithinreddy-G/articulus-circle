
#include "MyCanvas.h"
#include "CoordinateMapper.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>

MyCanvas::MyCanvas(Mode mode)
: mode_(mode),
  dragging_(false),
  circleResultValid_(false),
  fitValid_(false),
  centerX_(0.0),
  centerY_(0.0),
  radius_(0.0),
  innerRadius_(0.0),
  outerRadius_(0.0),
  status_(mode == Mode::Rasterization
          ? "Drag left mouse to draw a circle."
          : "Click points to select. G fits, C clears.")
{
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::display()
{
    clear();

    for (int i = 0; i < GridModel::Count; ++i) {
        const GridPoint& point = grid_.point(i);
        if (point.selected)
            drawPoint(static_cast<GLfloat>(point.x), static_cast<GLfloat>(point.y), 0, 0, 255);
        else
            drawPoint(static_cast<GLfloat>(point.x), static_cast<GLfloat>(point.y),
                      127, 127, 127);
    }

    GLfloat previousLineWidth = 1.0f;
    glGetFloatv(GL_LINE_WIDTH, &previousLineWidth);
    if (mode_ == Mode::Rasterization) {
        if (dragging_)
            drawCircle(static_cast<GLfloat>(centerX_),
                       static_cast<GLfloat>(centerY_),
                       static_cast<GLfloat>(std::max(0.0, radius_)),
                       0, 0, 255);
        else if (circleResultValid_) {
            glLineWidth(3.0f);
            drawCircle(static_cast<GLfloat>(centerX_),
                       static_cast<GLfloat>(centerY_),
                       static_cast<GLfloat>(std::max(0.0, radius_)),
                       0, 0, 255);
            glLineWidth(1.3f);
            if (innerRadius_ > 0.0)
                drawCircle(static_cast<GLfloat>(centerX_),
                           static_cast<GLfloat>(centerY_),
                           static_cast<GLfloat>(innerRadius_),
                           255, 0, 0);
            if (outerRadius_ > 0.0)
                drawCircle(static_cast<GLfloat>(centerX_),
                           static_cast<GLfloat>(centerY_),
                           static_cast<GLfloat>(outerRadius_),
                           255, 0, 0);
        }
    } else if (fitValid_) {
        glLineWidth(2.0f);
        drawCircle(static_cast<GLfloat>(centerX_),
                   static_cast<GLfloat>(centerY_),
                   static_cast<GLfloat>(std::max(0.0, radius_)),
                   255, 0, 0);
    }
    glLineWidth(static_cast<GLfloat>(previousLineWidth));

    glColor3ub(30, 30, 30);
    drawStatus(status_);
    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (mode_ == Mode::Rasterization) {
        if (button != GLUT_LEFT_BUTTON)
            return;
        const double logicalX = CoordinateMapper::mouseToLogicalX(
            x, _viewportX, static_cast<unsigned int>(_viewportWidth));
        const double logicalY = CoordinateMapper::mouseToLogicalY(
            y, _height, _viewportY, static_cast<unsigned int>(_viewportHeight));
        if (state == GLUT_DOWN) {
            grid_.clear();
            circleResultValid_ = false;
            dragging_ = true;
            centerX_ = logicalX;
            centerY_ = logicalY;
            radius_ = 0.0;
            status_ = "Drawing circle...";
        } else if (state == GLUT_UP && dragging_) {
            dragging_ = false;
            radius_ = std::sqrt((logicalX - centerX_) * (logicalX - centerX_) +
                                (logicalY - centerY_) * (logicalY - centerY_));
            CircleResult result = rasterizer_.rasterize(grid_, centerX_, centerY_, radius_);
            for (std::vector<int>::const_iterator it = result.pointIndices.begin();
                 it != result.pointIndices.end(); ++it)
                grid_.setSelected(*it, true);
            circleResultValid_ = true;
            innerRadius_ = result.hasInnerOuter ? result.innerRadius : 0.0;
            outerRadius_ = result.hasInnerOuter ? result.outerRadius : 0.0;
            if (result.pointIndices.empty())
                status_ = "No grid point met the radial tolerance.";
            else
                status_ = "Circle rasterized.";
        }
    } else if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        const double logicalX = CoordinateMapper::mouseToLogicalX(
            x, _viewportX, static_cast<unsigned int>(_viewportWidth));
        const double logicalY = CoordinateMapper::mouseToLogicalY(
            y, _height, _viewportY, static_cast<unsigned int>(_viewportHeight));
        const double threshold = 0.55 * grid_.spacing();
        const int index = grid_.findNearest(logicalX, logicalY, threshold);
        if (index >= 0) {
            grid_.toggle(index);
            fitValid_ = false;
            status_ = "Selection changed.";
        } else {
            status_ = "No grid point near click.";
        }
    }
    refresh();
}

void MyCanvas::onMouseMotion(int x, int y)
{
    if (mode_ == Mode::Rasterization && dragging_) {
        const double logicalX = CoordinateMapper::mouseToLogicalX(
            x, _viewportX, static_cast<unsigned int>(_viewportWidth));
        const double logicalY = CoordinateMapper::mouseToLogicalY(
            y, _height, _viewportY, static_cast<unsigned int>(_viewportHeight));
        radius_ = std::sqrt((logicalX - centerX_) * (logicalX - centerX_) +
                            (logicalY - centerY_) * (logicalY - centerY_));
        refresh();
    }
}

void MyCanvas::onKeyboard(unsigned char key, int /*x*/, int /*y*/)
{
    if (mode_ == Mode::BestFit) {
        if (key == 'G' || key == 'g') {
            CircleFit fit = fitter_.fit(grid_);
            fitValid_ = fit.valid;
            if (fit.valid) {
                centerX_ = fit.centerX;
                centerY_ = fit.centerY;
                radius_ = fit.radius;
            } else {
                centerX_ = 0.0;
                centerY_ = 0.0;
                radius_ = 0.0;
            }
            status_ = fit.status;
        } else if (key == 'C' || key == 'c') {
            grid_.clear();
            fitValid_ = false;
            centerX_ = 0.0;
            centerY_ = 0.0;
            radius_ = 0.0;
            status_ = "Selection cleared.";
        }
    }
    switch (key) {
    case 27: // ESC
        exit(0);
        break;
    default:
        break;
    }
    refresh();
}

void MyCanvas::reshape(GLuint width, GLuint height)
{
    Canvas::reshape(width, height);
}

void MyCanvas::drawStatus(const std::string& text) const
{
    glRasterPos2f(8.0f, 12.0f);
    for (std::string::const_iterator it = text.begin(); it != text.end(); ++it)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *it);
}
