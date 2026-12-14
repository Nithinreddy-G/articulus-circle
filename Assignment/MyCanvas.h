#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
#include "GridModel.h"
#include "CircleRasterizer.h"
#include "CircleFitter.h"
#include <string>

class MyCanvas : public Canvas
{
public:
    enum class Mode { Rasterization, BestFit };

    explicit MyCanvas(Mode mode);
    virtual ~MyCanvas();
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMotion(int x, int y) override;
    void reshape(GLuint width, GLuint height) override;

private:
    Mode mode_;
    GridModel grid_;
    CircleRasterizer rasterizer_;
    CircleFitter fitter_;
    bool dragging_;
    bool circleResultValid_;
    bool fitValid_;
    double centerX_;
    double centerY_;
    double radius_;
    double innerRadius_;
    double outerRadius_;
    std::string status_;

    void drawStatus(const std::string& text) const;
};

#endif // MyCanvas_h
