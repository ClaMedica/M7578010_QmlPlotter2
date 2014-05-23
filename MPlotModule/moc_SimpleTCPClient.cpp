/****************************************************************************
** Meta object code from reading C++ file 'SimpleTCPClient.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.3.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../QmlPlotter2/Libcpp/SimpleTCPClient.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'SimpleTCPClient.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.3.0. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
struct qt_meta_stringdata_SimpleTCPClient_t {
    QByteArrayData data[11];
    char stringdata[164];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_SimpleTCPClient_t, stringdata) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_SimpleTCPClient_t qt_meta_stringdata_SimpleTCPClient = {
    {
QT_MOC_LITERAL(0, 0, 15),
QT_MOC_LITERAL(1, 16, 15),
QT_MOC_LITERAL(2, 32, 0),
QT_MOC_LITERAL(3, 33, 18),
QT_MOC_LITERAL(4, 52, 9),
QT_MOC_LITERAL(5, 62, 8),
QT_MOC_LITERAL(6, 71, 28),
QT_MOC_LITERAL(7, 100, 11),
QT_MOC_LITERAL(8, 112, 10),
QT_MOC_LITERAL(9, 123, 17),
QT_MOC_LITERAL(10, 141, 22)
    },
    "SimpleTCPClient\0connectedToHost\0\0"
    "disconnectFromHost\0dataReady\0tcpError\0"
    "QAbstractSocket::SocketError\0onDataReady\0"
    "onTcpError\0onConnectedToHost\0"
    "onDisconnectedFromHost"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_SimpleTCPClient[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
       8,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       4,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   54,    2, 0x06 /* Public */,
       3,    0,   55,    2, 0x06 /* Public */,
       4,    0,   56,    2, 0x06 /* Public */,
       5,    1,   57,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       7,    0,   60,    2, 0x09 /* Protected */,
       8,    1,   61,    2, 0x09 /* Protected */,
       9,    0,   64,    2, 0x09 /* Protected */,
      10,    0,   65,    2, 0x09 /* Protected */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 6,    2,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 6,    2,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void SimpleTCPClient::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        SimpleTCPClient *_t = static_cast<SimpleTCPClient *>(_o);
        switch (_id) {
        case 0: _t->connectedToHost(); break;
        case 1: _t->disconnectFromHost(); break;
        case 2: _t->dataReady(); break;
        case 3: _t->tcpError((*reinterpret_cast< QAbstractSocket::SocketError(*)>(_a[1]))); break;
        case 4: _t->onDataReady(); break;
        case 5: _t->onTcpError((*reinterpret_cast< QAbstractSocket::SocketError(*)>(_a[1]))); break;
        case 6: _t->onConnectedToHost(); break;
        case 7: _t->onDisconnectedFromHost(); break;
        default: ;
        }
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<int*>(_a[0]) = -1; break;
        case 3:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QAbstractSocket::SocketError >(); break;
            }
            break;
        case 5:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<int*>(_a[0]) = -1; break;
            case 0:
                *reinterpret_cast<int*>(_a[0]) = qRegisterMetaType< QAbstractSocket::SocketError >(); break;
            }
            break;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        void **func = reinterpret_cast<void **>(_a[1]);
        {
            typedef void (SimpleTCPClient::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&SimpleTCPClient::connectedToHost)) {
                *result = 0;
            }
        }
        {
            typedef void (SimpleTCPClient::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&SimpleTCPClient::disconnectFromHost)) {
                *result = 1;
            }
        }
        {
            typedef void (SimpleTCPClient::*_t)();
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&SimpleTCPClient::dataReady)) {
                *result = 2;
            }
        }
        {
            typedef void (SimpleTCPClient::*_t)(QAbstractSocket::SocketError );
            if (*reinterpret_cast<_t *>(func) == static_cast<_t>(&SimpleTCPClient::tcpError)) {
                *result = 3;
            }
        }
    }
}

const QMetaObject SimpleTCPClient::staticMetaObject = {
    { &QObject::staticMetaObject, qt_meta_stringdata_SimpleTCPClient.data,
      qt_meta_data_SimpleTCPClient,  qt_static_metacall, 0, 0}
};


const QMetaObject *SimpleTCPClient::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *SimpleTCPClient::qt_metacast(const char *_clname)
{
    if (!_clname) return 0;
    if (!strcmp(_clname, qt_meta_stringdata_SimpleTCPClient.stringdata))
        return static_cast<void*>(const_cast< SimpleTCPClient*>(this));
    return QObject::qt_metacast(_clname);
}

int SimpleTCPClient::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 8)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 8)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    }
    return _id;
}

// SIGNAL 0
void SimpleTCPClient::connectedToHost()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// SIGNAL 1
void SimpleTCPClient::disconnectFromHost()
{
    QMetaObject::activate(this, &staticMetaObject, 1, 0);
}

// SIGNAL 2
void SimpleTCPClient::dataReady()
{
    QMetaObject::activate(this, &staticMetaObject, 2, 0);
}

// SIGNAL 3
void SimpleTCPClient::tcpError(QAbstractSocket::SocketError _t1)
{
    void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}
QT_END_MOC_NAMESPACE
