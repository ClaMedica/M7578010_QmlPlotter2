/****************************************************************************
** Meta object code from reading C++ file 'WaveFormTest.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.3.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../Test/WaveFormTest.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'WaveFormTest.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.3.0. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
struct qt_meta_stringdata_WaveFormTest_t {
    QByteArrayData data[23];
    char stringdata[267];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_WaveFormTest_t, stringdata) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_WaveFormTest_t qt_meta_stringdata_WaveFormTest = {
    {
QT_MOC_LITERAL(0, 0, 12),
QT_MOC_LITERAL(1, 13, 15),
QT_MOC_LITERAL(2, 29, 0),
QT_MOC_LITERAL(3, 30, 10),
QT_MOC_LITERAL(4, 41, 6),
QT_MOC_LITERAL(5, 48, 5),
QT_MOC_LITERAL(6, 54, 9),
QT_MOC_LITERAL(7, 64, 8),
QT_MOC_LITERAL(8, 73, 15),
QT_MOC_LITERAL(9, 89, 9),
QT_MOC_LITERAL(10, 99, 15),
QT_MOC_LITERAL(11, 115, 15),
QT_MOC_LITERAL(12, 131, 15),
QT_MOC_LITERAL(13, 147, 9),
QT_MOC_LITERAL(14, 157, 5),
QT_MOC_LITERAL(15, 163, 10),
QT_MOC_LITERAL(16, 174, 13),
QT_MOC_LITERAL(17, 188, 12),
QT_MOC_LITERAL(18, 201, 12),
QT_MOC_LITERAL(19, 214, 12),
QT_MOC_LITERAL(20, 227, 12),
QT_MOC_LITERAL(21, 240, 11),
QT_MOC_LITERAL(22, 252, 14)
    },
    "WaveFormTest\0waveformChanged\0\0frqChanged\0"
    "setFrq\0__frq\0setPeriod\0__period\0"
    "setWaveformSin0\0__setting\0setWaveformSin1\0"
    "setWaveformSin2\0setWaveformSin3\0"
    "onTimeout\0start\0serverPort\0serverAddress\0"
    "waveformSin0\0waveformSin1\0waveformSin2\0"
    "waveformSin3\0samplingFrq\0samplingPeriod"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_WaveFormTest[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
      10,   14, // methods
       8,   86, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       2,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   64,    2, 0x06 /* Public */,
       3,    0,   65,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       4,    1,   66,    2, 0x0a /* Public */,
       6,    1,   69,    2, 0x0a /* Public */,
       8,    1,   72,    2, 0x0a /* Public */,
      10,    1,   75,    2, 0x0a /* Public */,
      11,    1,   78,    2, 0x0a /* Public */,
      12,    1,   81,    2, 0x0a /* Public */,
      13,    0,   84,    2, 0x09 /* Protected */,

 // methods: name, argc, parameters, tag, flags
      14,    0,   85,    2, 0x02 /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void, QMetaType::QReal,    5,
    QMetaType::Void, QMetaType::QReal,    7,
    QMetaType::Void, QMetaType::QVariantList,    9,
    QMetaType::Void, QMetaType::QVariantList,    9,
    QMetaType::Void, QMetaType::QVariantList,    9,
    QMetaType::Void, QMetaType::QVariantList,    9,
    QMetaType::Void,

 // methods: parameters
    QMetaType::Void,

 // properties: name, type, flags
      15, QMetaType::Int, 0x00095001,
      16, QMetaType::QString, 0x00095001,
      17, QMetaType::QVariantList, 0x00495103,
      18, QMetaType::QVariantList, 0x00495103,
      19, QMetaType::QVariantList, 0x00495103,
      20, QMetaType::QVariantList, 0x00495103,
      21, QMetaType::QReal, 0x00495003,
      22, QMetaType::QReal, 0x00495003,

 // properties: notify_signal_id
       0,
       0,
       0,
       0,
       0,
       0,
       1,
       1,

       0        // eod
};

void WaveFormTest::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        WaveFormTest *_t = static_cast<WaveFormTest *>(_o);
        switch (_id) {
        case 0: _t->waveformChanged(); break;
        case 1: _t->frqChanged(); break;
        case 2: _t->setFrq((*reinterpret_cast< qreal(*)>(_a[1]))); break;
        case 3: _t->setPeriod((*reinterpret_cast< qreal(*)>(_a[1]))); break;
        case 4: _t->setWaveformSin0((*reinterpret_cast< QVariantList(*)>(_a[1]))); break;
        case 5: _t->setWaveformSin1((*reinterpret_cast< QVariantList(*)>(_a[1]))); break;
        case 6: _t->setWaveformSin2((*reinterpret_cast< QVariantList(*)>(_a[1]))); break;
        case 7: _t->setWaveformSin3((*reinterpret_cast< QVariantList(*)>(_a[1]))); break;
        case 8: _t->onTimeout(); break;
        case 9: _t->start(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        void **func = reinterpret_cast<void **>(_a[1]);
        {
            typedef void (WaveFormTest::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&WaveFormTest::waveformChanged)) {
                *result = 0;
            }
        }
        {
            typedef void (WaveFormTest::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&WaveFormTest::frqChanged)) {
                *result = 1;
            }
        }
    }
}

const QMetaObject WaveFormTest::staticMetaObject = {
    { &QObject::staticMetaObject, qt_meta_stringdata_WaveFormTest.data,
      qt_meta_data_WaveFormTest,  qt_static_metacall, 0, 0}
};


const QMetaObject *WaveFormTest::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *WaveFormTest::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_WaveFormTest.stringdata))
        return static_cast<void*>(const_cast< WaveFormTest*>(this));
    return QObject::qt_metacast(_clname);
}

int WaveFormTest::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 10)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 10;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 10)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 10;
    }
#ifndef QT_NO_PROPERTIES
      else if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< int*>(_v) = serverPort(); break;
        case 1: *reinterpret_cast< QString*>(_v) = serverAddress(); break;
        case 2: *reinterpret_cast< QVariantList*>(_v) = getWaveformSin0(); break;
        case 3: *reinterpret_cast< QVariantList*>(_v) = getWaveformSin1(); break;
        case 4: *reinterpret_cast< QVariantList*>(_v) = getWaveformSin2(); break;
        case 5: *reinterpret_cast< QVariantList*>(_v) = getWaveformSin3(); break;
        case 6: *reinterpret_cast< qreal*>(_v) = getFrq(); break;
        case 7: *reinterpret_cast< qreal*>(_v) = getPeriod(); break;
        }
        _id -= 8;
    } else if (_c == QMetaObject::WriteProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 2: setWaveformSin0(*reinterpret_cast< QVariantList*>(_v)); break;
        case 3: setWaveformSin1(*reinterpret_cast< QVariantList*>(_v)); break;
        case 4: setWaveformSin2(*reinterpret_cast< QVariantList*>(_v)); break;
        case 5: setWaveformSin3(*reinterpret_cast< QVariantList*>(_v)); break;
        case 6: setFrq(*reinterpret_cast< qreal*>(_v)); break;
        case 7: setPeriod(*reinterpret_cast< qreal*>(_v)); break;
        }
        _id -= 8;
    } else if (_c == QMetaObject::ResetProperty) {
        _id -= 8;
    } else if (_c == QMetaObject::QueryPropertyDesignable) {
        _id -= 8;
    } else if (_c == QMetaObject::QueryPropertyScriptable) {
        _id -= 8;
    } else if (_c == QMetaObject::QueryPropertyStored) {
        _id -= 8;
    } else if (_c == QMetaObject::QueryPropertyEditable) {
        _id -= 8;
    } else if (_c == QMetaObject::QueryPropertyUser) {
        _id -= 8;
    } else if (_c == QMetaObject::RegisterPropertyMetaType) {
        if (_id < 8)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 8;
    }
#endif // QT_NO_PROPERTIES
    return _id;
}

// SIGNAL 0
void WaveFormTest::waveformChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// SIGNAL 1
void WaveFormTest::frqChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}
QT_END_MOC_NAMESPACE
