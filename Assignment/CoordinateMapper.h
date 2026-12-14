#ifndef CoordinateMapper_h
#define CoordinateMapper_h

class CoordinateMapper {
public:
    static const double LogicalSize;
    static double mouseToLogicalX(int mouseX, int viewportX, unsigned int viewportWidth);
    static double mouseToLogicalY(int mouseY, unsigned int windowHeight, int viewportY,
                                  unsigned int viewportHeight);
};

#endif
