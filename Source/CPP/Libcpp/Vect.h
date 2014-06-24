#ifndef VECT_H
#define VECT_H

#include <QObject>
#include <QVector>
#include <QPointF>

class PointFVect: public QObject
{
    Q_OBJECT

public:
    explicit PointFVect(QObject *__pParnet = 0): QObject(__pParnet){vect.clear();}
    PointFVect(const PointFVect &__track):QObject(NULL){
        *this = __track;
    }
    ~PointFVect(){}

    PointFVect & operator= (const PointFVect &__other)
    {
        if (this != &__other) // protect against invalid self-assignment
        {
            this->vect = __other.vect;
        }
        // by convention, always return *this
        return *this;
    }

    QVector<QPointF> vect;
};

class DoubleVect: public QObject
{
    Q_OBJECT

public:
    explicit DoubleVect(QObject *__pParnet = 0): QObject(__pParnet){vect.clear();}
    DoubleVect(const DoubleVect &__vect):QObject(NULL){
        *this = __vect;
    }
    ~DoubleVect(){}

    DoubleVect & operator= (const DoubleVect &__other)
    {
        if (this != &__other) // protect against invalid self-assignment
        {
            this->vect = __other.vect;
        }
        // by convention, always return *this
        return *this;
    }

    QVector<double> vect;
};

class FloatVect: public QObject
{
    Q_OBJECT

public:
    explicit FloatVect(QObject *__pParnet = 0): QObject(__pParnet){vect.clear();}
    FloatVect(const FloatVect &__vect):QObject(NULL){
        *this = __vect;
    }
    ~FloatVect(){}

    FloatVect & operator= (const FloatVect &__other)
    {
        if (this != &__other) // protect against invalid self-assignment
        {
            this->vect = __other.vect;
        }
        // by convention, always return *this
        return *this;
    }

    QVector<float> vect;
};

Q_DECLARE_METATYPE(PointFVect)
Q_DECLARE_METATYPE(DoubleVect)
Q_DECLARE_METATYPE(FloatVect)

#endif // VECT_H
