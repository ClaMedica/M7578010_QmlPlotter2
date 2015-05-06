#ifndef PLOTGEOMETRIES_H
#define PLOTGEOMETRIES_H

#include <QSGGeometry>
#include <QSGGeometryNode>
#include <QSGFlatColorMaterial>

/**
 * @brief The LineGeometryBase class
 */
class LineGeometryBase : public QSGGeometryNode
{
public:
    LineGeometryBase();
    ~LineGeometryBase(){}
    bool setColor( const QColor &__color );
    bool setLineWidth(double __width);
    double lineWidth(){return m_lineWidth;}
    bool stippleEnable(bool __en, uint __factor = 3);

protected:
    QSGGeometry m_geometry;
    QSGFlatColorMaterial m_material;
    double m_lineWidth;
    uint m_stipplePattern;
    uint m_stippleFactor;
    bool m_stippleEn;
};

/**
 * @brief The PlotNode1D class
 */
class PlotNode1D : public LineGeometryBase
{
public:
    PlotNode1D();
    ~PlotNode1D(){}
    void setData( double *__data, int __count );
};

/**
 * @brief The PlotNode2D class
 */
class PlotNode2D: public LineGeometryBase
{
public:
    PlotNode2D();
    ~PlotNode2D(){}
    void setData(double *__xData, double *__yData, int __count );
};

/**
 * @brief The PlotGrid2DGeometry class
 */
class PlotGrid2DGeometry: public LineGeometryBase
{
public:
    PlotGrid2DGeometry();
    ~PlotGrid2DGeometry(){}
    void setData( double * __xData, double * __yData, int __count );
};

#endif // PLOTGEOMETRIES_H
