/****************************************************************************
** Meta object code from reading C++ file 'Plot2D.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.3.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../Source/Plot/Plot2D.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'Plot2D.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.3.0. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
struct qt_meta_stringdata_Plot2DAbstarct_t {
    QByteArrayData data[15];
    char stringdata[140];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_Plot2DAbstarct_t, stringdata) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_Plot2DAbstarct_t qt_meta_stringdata_Plot2DAbstarct = {
    {
QT_MOC_LITERAL(0, 0, 14),
QT_MOC_LITERAL(1, 15, 17),
QT_MOC_LITERAL(2, 33, 0),
QT_MOC_LITERAL(3, 34, 13),
QT_MOC_LITERAL(4, 48, 11),
QT_MOC_LITERAL(5, 60, 7),
QT_MOC_LITERAL(6, 68, 4),
QT_MOC_LITERAL(7, 73, 14),
QT_MOC_LITERAL(8, 88, 4),
QT_MOC_LITERAL(9, 93, 4),
QT_MOC_LITERAL(10, 98, 4),
QT_MOC_LITERAL(11, 103, 4),
QT_MOC_LITERAL(12, 108, 11),
QT_MOC_LITERAL(13, 120, 9),
QT_MOC_LITERAL(14, 130, 9)
    },
    "Plot2DAbstarct\0appearanceChanged\0\0"
    "limitsChanged\0enableTrack\0__track\0"
    "__en\0isTrackEnabled\0xMax\0xMin\0yMax\0"
    "yMin\0trackColors\0lineWidth\0maxTracks"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_Plot2DAbstarct[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
       4,   14, // methods
       7,   44, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       2,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   34,    2, 0x06 /* Public */,
       3,    0,   35,    2, 0x06 /* Public */,

 // methods: name, argc, parameters, tag, flags
       4,    2,   36,    2, 0x02 /* Public */,
       7,    1,   41,    2, 0x02 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,

 // methods: parameters
    QMetaType::Void, QMetaType::UInt, QMetaType::Bool,    5,    6,
    QMetaType::Bool, QMetaType::UInt,    5,

 // properties: name, type, flags
       8, QMetaType::Float, 0x00495103,
       9, QMetaType::Float, 0x00495103,
      10, QMetaType::Float, 0x00495103,
      11, QMetaType::Float, 0x00495103,
      12, QMetaType::QVariantList, 0x00495103,
      13, QMetaType::Float, 0x00495103,
      14, QMetaType::Float, 0x00095001,

 // properties: notify_signal_id
       1,
       1,
       1,
       1,
       0,
       0,
       0,

       0        // eod
};

void Plot2DAbstarct::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        Plot2DAbstarct *_t = static_cast<Plot2DAbstarct *>(_o);
        switch (_id) {
        case 0: _t->appearanceChanged(); break;
        case 1: _t->limitsChanged(); break;
        case 2: _t->enableTrack((*reinterpret_cast< uint(*)>(_a[1])),(*reinterpret_cast< bool(*)>(_a[2]))); break;
        case 3: { bool _r = _t->isTrackEnabled((*reinterpret_cast< uint(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = _r; }  break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        void **func = reinterpret_cast<void **>(_a[1]);
        {
            typedef void (Plot2DAbstarct::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&Plot2DAbstarct::appearanceChanged)) {
                *result = 0;
            }
        }
        {
            typedef void (Plot2DAbstarct::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&Plot2DAbstarct::limitsChanged)) {
                *result = 1;
            }
        }
    }
}

const QMetaObject Plot2DAbstarct::staticMetaObject = {
    { &QQuickItem::staticMetaObject, qt_meta_stringdata_Plot2DAbstarct.data,
      qt_meta_data_Plot2DAbstarct,  qt_static_metacall, 0, 0}
};


const QMetaObject *Plot2DAbstarct::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Plot2DAbstarct::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_Plot2DAbstarct.stringdata))
        return static_cast<void*>(const_cast< Plot2DAbstarct*>(this));
    return QQuickItem::qt_metacast(_clname);
}

int Plot2DAbstarct::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QQuickItem::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 4)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 4;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 4)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 4;
    }
#ifndef QT_NO_PROPERTIES
      else if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< float*>(_v) = xMax(); break;
        case 1: *reinterpret_cast< float*>(_v) = xMin(); break;
        case 2: *reinterpret_cast< float*>(_v) = yMax(); break;
        case 3: *reinterpret_cast< float*>(_v) = yMin(); break;
        case 4: *reinterpret_cast< QVariantList*>(_v) = trackColors(); break;
        case 5: *reinterpret_cast< float*>(_v) = lineWidth(); break;
        case 6: *reinterpret_cast< float*>(_v) = maxTracks(); break;
        }
        _id -= 7;
    } else if (_c == QMetaObject::WriteProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: setXMax(*reinterpret_cast< float*>(_v)); break;
        case 1: setXMin(*reinterpret_cast< float*>(_v)); break;
        case 2: setYMax(*reinterpret_cast< float*>(_v)); break;
        case 3: setYMin(*reinterpret_cast< float*>(_v)); break;
        case 4: setTrackColors(*reinterpret_cast< QVariantList*>(_v)); break;
        case 5: setLineWidth(*reinterpret_cast< float*>(_v)); break;
        }
        _id -= 7;
    } else if (_c == QMetaObject::ResetProperty) {
        _id -= 7;
    } else if (_c == QMetaObject::QueryPropertyDesignable) {
        _id -= 7;
    } else if (_c == QMetaObject::QueryPropertyScriptable) {
        _id -= 7;
    } else if (_c == QMetaObject::QueryPropertyStored) {
        _id -= 7;
    } else if (_c == QMetaObject::QueryPropertyEditable) {
        _id -= 7;
    } else if (_c == QMetaObject::QueryPropertyUser) {
        _id -= 7;
    } else if (_c == QMetaObject::RegisterPropertyMetaType) {
        if (_id < 7)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 7;
    }
#endif // QT_NO_PROPERTIES
    return _id;
}

// SIGNAL 0
void Plot2DAbstarct::appearanceChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// SIGNAL 1
void Plot2DAbstarct::limitsChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}
struct qt_meta_stringdata_Plot2DRealTime_t {
    QByteArrayData data[19];
    char stringdata[218];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_Plot2DRealTime_t, stringdata) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_Plot2DRealTime_t qt_meta_stringdata_Plot2DRealTime = {
    {
QT_MOC_LITERAL(0, 0, 14),
QT_MOC_LITERAL(1, 15, 13),
QT_MOC_LITERAL(2, 29, 0),
QT_MOC_LITERAL(3, 30, 14),
QT_MOC_LITERAL(4, 45, 9),
QT_MOC_LITERAL(5, 55, 18),
QT_MOC_LITERAL(6, 74, 15),
QT_MOC_LITERAL(7, 90, 11),
QT_MOC_LITERAL(8, 102, 21),
QT_MOC_LITERAL(9, 124, 8),
QT_MOC_LITERAL(10, 133, 5),
QT_MOC_LITERAL(11, 139, 4),
QT_MOC_LITERAL(12, 144, 10),
QT_MOC_LITERAL(13, 155, 13),
QT_MOC_LITERAL(14, 169, 11),
QT_MOC_LITERAL(15, 181, 14),
QT_MOC_LITERAL(16, 196, 7),
QT_MOC_LITERAL(17, 204, 4),
QT_MOC_LITERAL(18, 209, 8)
    },
    "Plot2DRealTime\0serverChanged\0\0"
    "runningChanged\0__running\0samplingFrqChanged\0"
    "pageTimeChanged\0timeChanged\0"
    "updateIntervalChanged\0pullData\0start\0"
    "stop\0serverPort\0serverAddress\0samplingFrq\0"
    "updateInterval\0running\0time\0pageTime"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_Plot2DRealTime[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
       9,   14, // methods
       7,   70, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       6,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   59,    2, 0x06 /* Public */,
       3,    1,   60,    2, 0x06 /* Public */,
       5,    0,   63,    2, 0x06 /* Public */,
       6,    0,   64,    2, 0x06 /* Public */,
       7,    0,   65,    2, 0x06 /* Public */,
       8,    0,   66,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       9,    0,   67,    2, 0x09 /* Protected */,

 // methods: name, argc, parameters, tag, flags
      10,    0,   68,    2, 0x02 /* Public */,
      11,    0,   69,    2, 0x02 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void, QMetaType::Bool,    4,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void,

 // methods: parameters
    QMetaType::Void,
    QMetaType::Void,

 // properties: name, type, flags
      12, QMetaType::Int, 0x00495103,
      13, QMetaType::QString, 0x00495103,
      14, QMetaType::Float, 0x00495103,
      15, QMetaType::Int, 0x00495103,
      16, QMetaType::Bool, 0x00495103,
      17, QMetaType::QReal, 0x00495001,
      18, QMetaType::Float, 0x00495103,

 // properties: notify_signal_id
       0,
       0,
       2,
       5,
       1,
       4,
       3,

       0        // eod
};

void Plot2DRealTime::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        Plot2DRealTime *_t = static_cast<Plot2DRealTime *>(_o);
        switch (_id) {
        case 0: _t->serverChanged(); break;
        case 1: _t->runningChanged((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 2: _t->samplingFrqChanged(); break;
        case 3: _t->pageTimeChanged(); break;
        case 4: _t->timeChanged(); break;
        case 5: _t->updateIntervalChanged(); break;
        case 6: _t->pullData(); break;
        case 7: _t->start(); break;
        case 8: _t->stop(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        void **func = reinterpret_cast<void **>(_a[1]);
        {
            typedef void (Plot2DRealTime::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&Plot2DRealTime::serverChanged)) {
                *result = 0;
            }
        }
        {
            typedef void (Plot2DRealTime::*_t)(bool );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&Plot2DRealTime::runningChanged)) {
                *result = 1;
            }
        }
        {
            typedef void (Plot2DRealTime::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&Plot2DRealTime::samplingFrqChanged)) {
                *result = 2;
            }
        }
        {
            typedef void (Plot2DRealTime::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&Plot2DRealTime::pageTimeChanged)) {
                *result = 3;
            }
        }
        {
            typedef void (Plot2DRealTime::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&Plot2DRealTime::timeChanged)) {
                *result = 4;
            }
        }
        {
            typedef void (Plot2DRealTime::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&Plot2DRealTime::updateIntervalChanged)) {
                *result = 5;
            }
        }
    }
}

const QMetaObject Plot2DRealTime::staticMetaObject = {
    { &Plot2DAbstarct::staticMetaObject, qt_meta_stringdata_Plot2DRealTime.data,
      qt_meta_data_Plot2DRealTime,  qt_static_metacall, 0, 0}
};


const QMetaObject *Plot2DRealTime::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Plot2DRealTime::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_Plot2DRealTime.stringdata))
        return static_cast<void*>(const_cast< Plot2DRealTime*>(this));
    return Plot2DAbstarct::qt_metacast(_clname);
}

int Plot2DRealTime::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = Plot2DAbstarct::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 9)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 9;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 9)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 9;
    }
#ifndef QT_NO_PROPERTIES
      else if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< int*>(_v) = serverPort(); break;
        case 1: *reinterpret_cast< QString*>(_v) = serverAddress(); break;
        case 2: *reinterpret_cast< float*>(_v) = samplingFrq(); break;
        case 3: *reinterpret_cast< int*>(_v) = updateInterval(); break;
        case 4: *reinterpret_cast< bool*>(_v) = running(); break;
        case 5: *reinterpret_cast< qreal*>(_v) = time(); break;
        case 6: *reinterpret_cast< float*>(_v) = pageTime(); break;
        }
        _id -= 7;
    } else if (_c == QMetaObject::WriteProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: setServerPort(*reinterpret_cast< int*>(_v)); break;
        case 1: setServerAddress(*reinterpret_cast< QString*>(_v)); break;
        case 2: setSamplingFrq(*reinterpret_cast< float*>(_v)); break;
        case 3: setUpdateInterval(*reinterpret_cast< int*>(_v)); break;
        case 4: setRunning(*reinterpret_cast< bool*>(_v)); break;
        case 6: setPageTime(*reinterpret_cast< float*>(_v)); break;
        }
        _id -= 7;
    } else if (_c == QMetaObject::ResetProperty) {
        _id -= 7;
    } else if (_c == QMetaObject::QueryPropertyDesignable) {
        _id -= 7;
    } else if (_c == QMetaObject::QueryPropertyScriptable) {
        _id -= 7;
    } else if (_c == QMetaObject::QueryPropertyStored) {
        _id -= 7;
    } else if (_c == QMetaObject::QueryPropertyEditable) {
        _id -= 7;
    } else if (_c == QMetaObject::QueryPropertyUser) {
        _id -= 7;
    } else if (_c == QMetaObject::RegisterPropertyMetaType) {
        if (_id < 7)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 7;
    }
#endif // QT_NO_PROPERTIES
    return _id;
}

// SIGNAL 0
void Plot2DRealTime::serverChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// SIGNAL 1
void Plot2DRealTime::runningChanged(bool _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void Plot2DRealTime::samplingFrqChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, 0);
}

// SIGNAL 3
void Plot2DRealTime::pageTimeChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, 0);
}

// SIGNAL 4
void Plot2DRealTime::timeChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 4, 0);
}

// SIGNAL 5
void Plot2DRealTime::updateIntervalChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 5, 0);
}
struct qt_meta_stringdata_Plot2DStationary_t {
    QByteArrayData data[12];
    char stringdata[102];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_Plot2DStationary_t, stringdata) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_Plot2DStationary_t qt_meta_stringdata_Plot2DStationary = {
    {
QT_MOC_LITERAL(0, 0, 16),
QT_MOC_LITERAL(1, 17, 5),
QT_MOC_LITERAL(2, 23, 0),
QT_MOC_LITERAL(3, 24, 7),
QT_MOC_LITERAL(4, 32, 3),
QT_MOC_LITERAL(5, 36, 10),
QT_MOC_LITERAL(6, 47, 10),
QT_MOC_LITERAL(7, 58, 6),
QT_MOC_LITERAL(8, 65, 8),
QT_MOC_LITERAL(9, 74, 8),
QT_MOC_LITERAL(10, 83, 9),
QT_MOC_LITERAL(11, 93, 8)
    },
    "Plot2DStationary\0drawP\0\0MTrack*\0__t\0"
    "updateData\0__trackNum\0float*\0__pDataX\0"
    "__pDataY\0__dataLen\0__update"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_Plot2DStationary[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
       3,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    1,   29,    2, 0x0a /* Public */,
       5,    5,   32,    2, 0x0a /* Public */,
       5,    4,   43,    2, 0x2a /* Public | MethodCloned */,

 // slots: parameters
    QMetaType::Void, 0x80000000 | 3,    4,
    QMetaType::Void, QMetaType::UInt, 0x80000000 | 7, 0x80000000 | 7, QMetaType::Int, QMetaType::Bool,    6,    8,    9,   10,   11,
    QMetaType::Void, QMetaType::UInt, 0x80000000 | 7, 0x80000000 | 7, QMetaType::Int,    6,    8,    9,   10,

       0        // eod
};

void Plot2DStationary::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        Plot2DStationary *_t = static_cast<Plot2DStationary *>(_o);
        switch (_id) {
        case 0: _t->drawP((*reinterpret_cast< MTrack*(*)>(_a[1]))); break;
        case 1: _t->updateData((*reinterpret_cast< uint(*)>(_a[1])),(*reinterpret_cast< float*(*)>(_a[2])),(*reinterpret_cast< float*(*)>(_a[3])),(*reinterpret_cast< int(*)>(_a[4])),(*reinterpret_cast< bool(*)>(_a[5]))); break;
        case 2: _t->updateData((*reinterpret_cast< uint(*)>(_a[1])),(*reinterpret_cast< float*(*)>(_a[2])),(*reinterpret_cast< float*(*)>(_a[3])),(*reinterpret_cast< int(*)>(_a[4]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 0:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< MTrack* >(); break;
            }
            break;
        }
    }
}

const QMetaObject Plot2DStationary::staticMetaObject = {
    { &Plot2DAbstarct::staticMetaObject, qt_meta_stringdata_Plot2DStationary.data,
      qt_meta_data_Plot2DStationary,  qt_static_metacall, 0, 0}
};


const QMetaObject *Plot2DStationary::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Plot2DStationary::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_Plot2DStationary.stringdata))
        return static_cast<void*>(const_cast< Plot2DStationary*>(this));
    return Plot2DAbstarct::qt_metacast(_clname);
}

int Plot2DStationary::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = Plot2DAbstarct::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 3)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 3)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    }
    return _id;
}
struct qt_meta_stringdata_PlotGrid2D_t {
    QByteArrayData data[44];
    char stringdata[499];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_PlotGrid2D_t, stringdata) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_PlotGrid2D_t qt_meta_stringdata_PlotGrid2D = {
    {
QT_MOC_LITERAL(0, 0, 10),
QT_MOC_LITERAL(1, 11, 17),
QT_MOC_LITERAL(2, 29, 0),
QT_MOC_LITERAL(3, 30, 20),
QT_MOC_LITERAL(4, 51, 13),
QT_MOC_LITERAL(5, 65, 7),
QT_MOC_LITERAL(6, 73, 5),
QT_MOC_LITERAL(7, 79, 7),
QT_MOC_LITERAL(8, 87, 5),
QT_MOC_LITERAL(9, 93, 7),
QT_MOC_LITERAL(10, 101, 7),
QT_MOC_LITERAL(11, 109, 12),
QT_MOC_LITERAL(12, 122, 10),
QT_MOC_LITERAL(13, 133, 12),
QT_MOC_LITERAL(14, 146, 12),
QT_MOC_LITERAL(15, 159, 8),
QT_MOC_LITERAL(16, 168, 12),
QT_MOC_LITERAL(17, 181, 7),
QT_MOC_LITERAL(18, 189, 12),
QT_MOC_LITERAL(19, 202, 4),
QT_MOC_LITERAL(20, 207, 16),
QT_MOC_LITERAL(21, 224, 8),
QT_MOC_LITERAL(22, 233, 15),
QT_MOC_LITERAL(23, 249, 15),
QT_MOC_LITERAL(24, 265, 15),
QT_MOC_LITERAL(25, 281, 15),
QT_MOC_LITERAL(26, 297, 15),
QT_MOC_LITERAL(27, 313, 19),
QT_MOC_LITERAL(28, 333, 4),
QT_MOC_LITERAL(29, 338, 4),
QT_MOC_LITERAL(30, 343, 4),
QT_MOC_LITERAL(31, 348, 4),
QT_MOC_LITERAL(32, 353, 9),
QT_MOC_LITERAL(33, 363, 9),
QT_MOC_LITERAL(34, 373, 9),
QT_MOC_LITERAL(35, 383, 9),
QT_MOC_LITERAL(36, 393, 9),
QT_MOC_LITERAL(37, 403, 13),
QT_MOC_LITERAL(38, 417, 12),
QT_MOC_LITERAL(39, 430, 12),
QT_MOC_LITERAL(40, 443, 12),
QT_MOC_LITERAL(41, 456, 12),
QT_MOC_LITERAL(42, 469, 12),
QT_MOC_LITERAL(43, 482, 16)
    },
    "PlotGrid2D\0appearanceChanged\0\0"
    "appearanceSubChanged\0limitsChanged\0"
    "setXmax\0__max\0setXmin\0__min\0setYmax\0"
    "setYmin\0setNumXlines\0__numLines\0"
    "setNumYlines\0setLineWidth\0__lWidth\0"
    "setLineColor\0__color\0setStippleEn\0"
    "__en\0setStippleFactor\0__factor\0"
    "setNumXlinesSub\0setNumYlinesSub\0"
    "setLineWidthSub\0setLineColorSub\0"
    "setStippleEnSub\0setStippleFactorSub\0"
    "xMax\0xMin\0yMax\0yMin\0numXlines\0numYlines\0"
    "lineWidth\0lineColor\0stippleEn\0"
    "stippleFactor\0numXlinesSub\0numYlinesSub\0"
    "lineWidthSub\0lineColorSub\0stippleEnSub\0"
    "stippleFactorSub"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_PlotGrid2D[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
      19,   14, // methods
      16,  160, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       3,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,  109,    2, 0x06 /* Public */,
       3,    0,  110,    2, 0x06 /* Public */,
       4,    0,  111,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       5,    1,  112,    2, 0x0a /* Public */,
       7,    1,  115,    2, 0x0a /* Public */,
       9,    1,  118,    2, 0x0a /* Public */,
      10,    1,  121,    2, 0x0a /* Public */,
      11,    1,  124,    2, 0x0a /* Public */,
      13,    1,  127,    2, 0x0a /* Public */,
      14,    1,  130,    2, 0x0a /* Public */,
      16,    1,  133,    2, 0x0a /* Public */,
      18,    1,  136,    2, 0x0a /* Public */,
      20,    1,  139,    2, 0x0a /* Public */,
      22,    1,  142,    2, 0x0a /* Public */,
      23,    1,  145,    2, 0x0a /* Public */,
      24,    1,  148,    2, 0x0a /* Public */,
      25,    1,  151,    2, 0x0a /* Public */,
      26,    1,  154,    2, 0x0a /* Public */,
      27,    1,  157,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void, QMetaType::QReal,    6,
    QMetaType::Void, QMetaType::QReal,    8,
    QMetaType::Void, QMetaType::QReal,    6,
    QMetaType::Void, QMetaType::QReal,    8,
    QMetaType::Void, QMetaType::Int,   12,
    QMetaType::Void, QMetaType::Int,   12,
    QMetaType::Void, QMetaType::QReal,   15,
    QMetaType::Void, QMetaType::QColor,   17,
    QMetaType::Void, QMetaType::Bool,   19,
    QMetaType::Void, QMetaType::UInt,   21,
    QMetaType::Void, QMetaType::Int,   12,
    QMetaType::Void, QMetaType::Int,   12,
    QMetaType::Void, QMetaType::QReal,   15,
    QMetaType::Void, QMetaType::QColor,   17,
    QMetaType::Void, QMetaType::Bool,   19,
    QMetaType::Void, QMetaType::UInt,   21,

 // properties: name, type, flags
      28, QMetaType::QReal, 0x00495003,
      29, QMetaType::QReal, 0x00495003,
      30, QMetaType::QReal, 0x00495003,
      31, QMetaType::QReal, 0x00495003,
      32, QMetaType::Int, 0x00495103,
      33, QMetaType::Int, 0x00495103,
      34, QMetaType::QReal, 0x00495103,
      35, QMetaType::QColor, 0x00495103,
      36, QMetaType::Bool, 0x00495103,
      37, QMetaType::UInt, 0x00495103,
      38, QMetaType::Int, 0x00495103,
      39, QMetaType::Int, 0x00495103,
      40, QMetaType::QReal, 0x00495103,
      41, QMetaType::QColor, 0x00495103,
      42, QMetaType::Bool, 0x00495103,
      43, QMetaType::UInt, 0x00495103,

 // properties: notify_signal_id
       2,
       2,
       2,
       2,
       0,
       0,
       0,
       0,
       0,
       0,
       1,
       1,
       1,
       1,
       1,
       1,

       0        // eod
};

void PlotGrid2D::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        PlotGrid2D *_t = static_cast<PlotGrid2D *>(_o);
        switch (_id) {
        case 0: _t->appearanceChanged(); break;
        case 1: _t->appearanceSubChanged(); break;
        case 2: _t->limitsChanged(); break;
        case 3: _t->setXmax((*reinterpret_cast< qreal(*)>(_a[1]))); break;
        case 4: _t->setXmin((*reinterpret_cast< qreal(*)>(_a[1]))); break;
        case 5: _t->setYmax((*reinterpret_cast< qreal(*)>(_a[1]))); break;
        case 6: _t->setYmin((*reinterpret_cast< qreal(*)>(_a[1]))); break;
        case 7: _t->setNumXlines((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 8: _t->setNumYlines((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 9: _t->setLineWidth((*reinterpret_cast< qreal(*)>(_a[1]))); break;
        case 10: _t->setLineColor((*reinterpret_cast< QColor(*)>(_a[1]))); break;
        case 11: _t->setStippleEn((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 12: _t->setStippleFactor((*reinterpret_cast< uint(*)>(_a[1]))); break;
        case 13: _t->setNumXlinesSub((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 14: _t->setNumYlinesSub((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 15: _t->setLineWidthSub((*reinterpret_cast< qreal(*)>(_a[1]))); break;
        case 16: _t->setLineColorSub((*reinterpret_cast< QColor(*)>(_a[1]))); break;
        case 17: _t->setStippleEnSub((*reinterpret_cast< bool(*)>(_a[1]))); break;
        case 18: _t->setStippleFactorSub((*reinterpret_cast< uint(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        void **func = reinterpret_cast<void **>(_a[1]);
        {
            typedef void (PlotGrid2D::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PlotGrid2D::appearanceChanged)) {
                *result = 0;
            }
        }
        {
            typedef void (PlotGrid2D::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PlotGrid2D::appearanceSubChanged)) {
                *result = 1;
            }
        }
        {
            typedef void (PlotGrid2D::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&PlotGrid2D::limitsChanged)) {
                *result = 2;
            }
        }
    }
}

const QMetaObject PlotGrid2D::staticMetaObject = {
    { &QQuickItem::staticMetaObject, qt_meta_stringdata_PlotGrid2D.data,
      qt_meta_data_PlotGrid2D,  qt_static_metacall, 0, 0}
};


const QMetaObject *PlotGrid2D::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *PlotGrid2D::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_PlotGrid2D.stringdata))
        return static_cast<void*>(const_cast< PlotGrid2D*>(this));
    return QQuickItem::qt_metacast(_clname);
}

int PlotGrid2D::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QQuickItem::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 19)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 19;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 19)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 19;
    }
#ifndef QT_NO_PROPERTIES
      else if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< qreal*>(_v) = xMax(); break;
        case 1: *reinterpret_cast< qreal*>(_v) = xMin(); break;
        case 2: *reinterpret_cast< qreal*>(_v) = yMax(); break;
        case 3: *reinterpret_cast< qreal*>(_v) = yMin(); break;
        case 4: *reinterpret_cast< int*>(_v) = numXlines(); break;
        case 5: *reinterpret_cast< int*>(_v) = numYlines(); break;
        case 6: *reinterpret_cast< qreal*>(_v) = lineWidth(); break;
        case 7: *reinterpret_cast< QColor*>(_v) = lineColor(); break;
        case 8: *reinterpret_cast< bool*>(_v) = stippleEn(); break;
        case 9: *reinterpret_cast< uint*>(_v) = stippleFactor(); break;
        case 10: *reinterpret_cast< int*>(_v) = numXlinesSub(); break;
        case 11: *reinterpret_cast< int*>(_v) = numYlinesSub(); break;
        case 12: *reinterpret_cast< qreal*>(_v) = lineWidthSub(); break;
        case 13: *reinterpret_cast< QColor*>(_v) = lineColorSub(); break;
        case 14: *reinterpret_cast< bool*>(_v) = stippleEnSub(); break;
        case 15: *reinterpret_cast< uint*>(_v) = stippleFactorSub(); break;
        }
        _id -= 16;
    } else if (_c == QMetaObject::WriteProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: setXmax(*reinterpret_cast< qreal*>(_v)); break;
        case 1: setXmin(*reinterpret_cast< qreal*>(_v)); break;
        case 2: setYmax(*reinterpret_cast< qreal*>(_v)); break;
        case 3: setYmin(*reinterpret_cast< qreal*>(_v)); break;
        case 4: setNumXlines(*reinterpret_cast< int*>(_v)); break;
        case 5: setNumYlines(*reinterpret_cast< int*>(_v)); break;
        case 6: setLineWidth(*reinterpret_cast< qreal*>(_v)); break;
        case 7: setLineColor(*reinterpret_cast< QColor*>(_v)); break;
        case 8: setStippleEn(*reinterpret_cast< bool*>(_v)); break;
        case 9: setStippleFactor(*reinterpret_cast< uint*>(_v)); break;
        case 10: setNumXlinesSub(*reinterpret_cast< int*>(_v)); break;
        case 11: setNumYlinesSub(*reinterpret_cast< int*>(_v)); break;
        case 12: setLineWidthSub(*reinterpret_cast< qreal*>(_v)); break;
        case 13: setLineColorSub(*reinterpret_cast< QColor*>(_v)); break;
        case 14: setStippleEnSub(*reinterpret_cast< bool*>(_v)); break;
        case 15: setStippleFactorSub(*reinterpret_cast< uint*>(_v)); break;
        }
        _id -= 16;
    } else if (_c == QMetaObject::ResetProperty) {
        _id -= 16;
    } else if (_c == QMetaObject::QueryPropertyDesignable) {
        _id -= 16;
    } else if (_c == QMetaObject::QueryPropertyScriptable) {
        _id -= 16;
    } else if (_c == QMetaObject::QueryPropertyStored) {
        _id -= 16;
    } else if (_c == QMetaObject::QueryPropertyEditable) {
        _id -= 16;
    } else if (_c == QMetaObject::QueryPropertyUser) {
        _id -= 16;
    } else if (_c == QMetaObject::RegisterPropertyMetaType) {
        if (_id < 16)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 16;
    }
#endif // QT_NO_PROPERTIES
    return _id;
}

// SIGNAL 0
void PlotGrid2D::appearanceChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// SIGNAL 1
void PlotGrid2D::appearanceSubChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// SIGNAL 2
void PlotGrid2D::limitsChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, 0);
}
QT_END_MOC_NAMESPACE
