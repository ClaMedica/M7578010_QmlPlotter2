/****************************************************************************
** Meta object code from reading C++ file 'dcursor.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.3.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../QmlPlotter2/Plot/Tools/dcursor.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'dcursor.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.3.0. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
struct qt_meta_stringdata_DCursor_t {
    QByteArrayData data[12];
    char stringdata[122];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_DCursor_t, stringdata) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_DCursor_t qt_meta_stringdata_DCursor = {
    {
QT_MOC_LITERAL(0, 0, 7),
QT_MOC_LITERAL(1, 8, 18),
QT_MOC_LITERAL(2, 27, 0),
QT_MOC_LITERAL(3, 28, 12),
QT_MOC_LITERAL(4, 41, 13),
QT_MOC_LITERAL(5, 55, 13),
QT_MOC_LITERAL(6, 69, 13),
QT_MOC_LITERAL(7, 83, 11),
QT_MOC_LITERAL(8, 95, 5),
QT_MOC_LITERAL(9, 101, 6),
QT_MOC_LITERAL(10, 108, 6),
QT_MOC_LITERAL(11, 115, 6)
    },
    "DCursor\0orientationChanged\0\0valueChanged\0"
    "numberChanged\0coloreChanged\0lockedChanged\0"
    "orientation\0value\0number\0colore\0locked"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_DCursor[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
       5,   14, // methods
       5,   44, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       5,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   39,    2, 0x06 /* Public */,
       3,    0,   40,    2, 0x06 /* Public */,
       4,    0,   41,    2, 0x06 /* Public */,
       5,    0,   42,    2, 0x06 /* Public */,
       6,    0,   43,    2, 0x06 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // properties: name, type, flags
       7, QMetaType::Bool, 0x00495103,
       8, QMetaType::Double, 0x00495103,
       9, QMetaType::UInt, 0x00495103,
      10, QMetaType::QString, 0x00495103,
      11, QMetaType::Bool, 0x00495103,

 // properties: notify_signal_id
       0,
       1,
       2,
       3,
       4,

       0        // eod
};

void DCursor::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        DCursor *_t = static_cast<DCursor *>(_o);
        switch (_id) {
        case 0: _t->orientationChanged(); break;
        case 1: _t->valueChanged(); break;
        case 2: _t->numberChanged(); break;
        case 3: _t->coloreChanged(); break;
        case 4: _t->lockedChanged(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        void **func = reinterpret_cast<void **>(_a[1]);
        {
            typedef void (DCursor::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&DCursor::orientationChanged)) {
                *result = 0;
            }
        }
        {
            typedef void (DCursor::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&DCursor::valueChanged)) {
                *result = 1;
            }
        }
        {
            typedef void (DCursor::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&DCursor::numberChanged)) {
                *result = 2;
            }
        }
        {
            typedef void (DCursor::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&DCursor::coloreChanged)) {
                *result = 3;
            }
        }
        {
            typedef void (DCursor::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&DCursor::lockedChanged)) {
                *result = 4;
            }
        }
    }
    Q_UNUSED(_a);
}

const QMetaObject DCursor::staticMetaObject = {
    { &QQuickItem::staticMetaObject, qt_meta_stringdata_DCursor.data,
      qt_meta_data_DCursor,  qt_static_metacall, 0, 0}
};


const QMetaObject *DCursor::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *DCursor::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_DCursor.stringdata))
        return static_cast<void*>(const_cast< DCursor*>(this));
    return QQuickItem::qt_metacast(_clname);
}

int DCursor::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QQuickItem::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 5)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 5;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 5)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 5;
    }
#ifndef QT_NO_PROPERTIES
      else if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< bool*>(_v) = orientation(); break;
        case 1: *reinterpret_cast< double*>(_v) = value(); break;
        case 2: *reinterpret_cast< uint*>(_v) = number(); break;
        case 3: *reinterpret_cast< QString*>(_v) = colore(); break;
        case 4: *reinterpret_cast< bool*>(_v) = locked(); break;
        }
        _id -= 5;
    } else if (_c == QMetaObject::WriteProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: setOrientation(*reinterpret_cast< bool*>(_v)); break;
        case 1: setValue(*reinterpret_cast< double*>(_v)); break;
        case 2: setNumber(*reinterpret_cast< uint*>(_v)); break;
        case 3: setColore(*reinterpret_cast< QString*>(_v)); break;
        case 4: setLocked(*reinterpret_cast< bool*>(_v)); break;
        }
        _id -= 5;
    } else if (_c == QMetaObject::ResetProperty) {
        _id -= 5;
    } else if (_c == QMetaObject::QueryPropertyDesignable) {
        _id -= 5;
    } else if (_c == QMetaObject::QueryPropertyScriptable) {
        _id -= 5;
    } else if (_c == QMetaObject::QueryPropertyStored) {
        _id -= 5;
    } else if (_c == QMetaObject::QueryPropertyEditable) {
        _id -= 5;
    } else if (_c == QMetaObject::QueryPropertyUser) {
        _id -= 5;
    } else if (_c == QMetaObject::RegisterPropertyMetaType) {
        if (_id < 5)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 5;
    }
#endif // QT_NO_PROPERTIES
    return _id;
}

// SIGNAL 0
void DCursor::orientationChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// SIGNAL 1
void DCursor::valueChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// SIGNAL 2
void DCursor::numberChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, 0);
}

// SIGNAL 3
void DCursor::coloreChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, 0);
}

// SIGNAL 4
void DCursor::lockedChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 4, 0);
}
QT_END_MOC_NAMESPACE
