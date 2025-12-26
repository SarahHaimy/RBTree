#include "Backend.h"
#include <QDebug>

Backend::Backend(QObject *parent)
    : QObject(parent), m_message("Hello from C++ Backend!")
{
}

QString Backend::message() const
{
    return m_message;
}

void Backend::setMessage(const QString &msg)
{
    if (m_message != msg) {
        m_message = msg;
        emit messageChanged();
    }
}

void Backend::printMessage()
{
    qDebug() << "Backend message:" << m_message;
}
