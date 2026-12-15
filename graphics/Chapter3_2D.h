#pragma once
#include "FrameBuffer.h"
void drawLineBresenham(FrameBuffer &image, int x1, int y1, int x2, int y2, Color color);
void drawLineMidpoint(FrameBuffer &image, int x1, int y1, int x2, int y2, Color color);
void putSymmetricPixels(FrameBuffer &image, int xc, int yc, int x, int y, Color color, bool eight);
void drawCircleBresenham(FrameBuffer &image, int xc, int yc, int radius, Color color);
void drawCircleMidpoint(FrameBuffer &image, int xc, int yc, int radius, Color color);
void drawEllipseMidpoint(FrameBuffer &image, int xc, int yc, int a, int b, Color color);
int regionCode(Point2D point, Rect window);
bool clipLineCohenSutherland(Point2D &first, Point2D &second, Rect window);
bool clipLineBinarySubdivision(Point2D &first, Point2D &second, Rect window);
std::vector<Point2D> clipPolygonSutherlandHodgman(std::vector<Point2D> polygon, Rect window);
void fillPolygonScanline(FrameBuffer &image, const std::vector<Point2D> &polygon, Color color);
void boundaryFill(FrameBuffer &image, int x, int y, Color fill, Color boundary);
Matrix3 identity2D();
Matrix3 combine2D(Matrix3 first, Matrix3 second);
Matrix3 translate2D(double tx, double ty);
Matrix3 rotate2D(double theta);
Matrix3 scale2D(double sx, double sy);
Point2D transform2D(Point2D point, Matrix3 matrix);
