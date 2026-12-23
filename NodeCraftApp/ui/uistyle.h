#ifndef UISTYLE_H
#define UISTYLE_H

#include <QMainWindow>
#include <QWidget>
#include <QLabel>
#include <QPainter>
#include <QPainterPath>
#include <QMap>
#include <QPoint>
#include <QColor>
#include <QPen>
#include <QFont>
#include <QSize>
#include <QPointer>
#include <QTimer>
#include <QGuiApplication>
#include <QScreen>
#include <algorithm>
#include <functional>
#include "RBTree.h"

namespace UiStyle {

inline void syncWindowToScreen(QMainWindow* win)
{
    if (!win) return;
    QScreen* screen = QGuiApplication::primaryScreen();
    if (!screen) return;

    QRect geo = screen->availableGeometry();
    if (geo.width() <= 0 || geo.height() <= 0) {
        geo = screen->geometry();
    }
    if (geo.width() > 0 && geo.height() > 0) {
        win->setGeometry(geo);
        if (!win->isMaximized()) {
            win->showMaximized();
        }
    }
}

inline void showAppWindow(QMainWindow* win, bool deleteOnClose = true)
{
    if (!win) return;
    if (deleteOnClose) {
        win->setAttribute(Qt::WA_DeleteOnClose, true);
    }
#ifdef Q_OS_WASM
    // Show first with a valid non-zero default size so Qt's WebGL canvas initializes cleanly
    // while #screen is transitioning from display:none, then expand once screen geometry is ready.
    win->setWindowFlags(Qt::Window | Qt::FramelessWindowHint);
    win->show();
    QPointer<QMainWindow> safeWin(win);
    if (QScreen* screen = QGuiApplication::primaryScreen()) {
        QObject::connect(screen, &QScreen::geometryChanged, win, [safeWin](const QRect&) {
            syncWindowToScreen(safeWin);
        });
        QObject::connect(screen, &QScreen::availableGeometryChanged, win, [safeWin](const QRect&) {
            syncWindowToScreen(safeWin);
        });
    }
    QTimer::singleShot(0, win, [safeWin]() {
        syncWindowToScreen(safeWin);
    });
#else
    win->showMaximized();
#endif
}

inline int computeTreeHeight(const Node<int>* node, const Node<int>* nil)
{
    if (!node || node == nil) return 0;
    return 1 + std::max(computeTreeHeight(node->leftChild, nil),
                        computeTreeHeight(node->rightChild, nil));
}

inline QString nodeStyleSheet(Color color, bool selected, int diameter)
{
    const int radius = diameter / 2;
    const QString bg = (color == RED) ? "#DC2626" : "#111827";
    const QString hoverBg = (color == RED) ? "#EF4444" : "#1F2937";
    const QString border = selected
        ? "3px solid #FACC15"
        : (color == RED ? "2px solid #991B1B" : "2px solid #374151");
    const int fontSize = std::max(12, diameter / 3);

    return QString(
        "QLabel {"
        "  border-radius: %1px;"
        "  background-color: %2;"
        "  color: #FFFFFF;"
        "  font-weight: 700;"
        "  font-size: %3px;"
        "  border: %4;"
        "}"
        "QLabel:hover {"
        "  background-color: %5;"
        "}"
    ).arg(radius).arg(bg).arg(fontSize).arg(border).arg(hoverBg);
}

inline void paintTreeEdges(QPainter& painter,
                           const RBTree<int>* tree,
                           const QMap<int, QPoint>& nodePositions,
                           int selectedKey = -1,
                           int nodeRadius = 25)
{
    if (!tree) return;

    painter.setRenderHint(QPainter::Antialiasing, true);

    QPen edgePen(QColor("#1E293B"), 2.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    painter.setPen(edgePen);

    Node<int>* nil = tree->getNil();
    std::function<void(Node<int>*)> drawEdges = [&](Node<int>* node)
    {
        if (!node || node == nil) return;
        if (!nodePositions.contains(node->data)) return;

        const QPoint parentPos = nodePositions[node->data];

        if (node->leftChild != nil && nodePositions.contains(node->leftChild->data)) {
            painter.drawLine(parentPos, nodePositions[node->leftChild->data]);
        }
        if (node->rightChild != nil && nodePositions.contains(node->rightChild->data)) {
            painter.drawLine(parentPos, nodePositions[node->rightChild->data]);
        }

        drawEdges(node->leftChild);
        drawEdges(node->rightChild);
    };

    drawEdges(tree->getRoot());

    if (selectedKey != -1 && nodePositions.contains(selectedKey)) {
        const QPoint center = nodePositions[selectedKey];
        const int tipX = center.x() - nodeRadius - 8;
        const int baseX = tipX - 14;

        QPainterPath arrow;
        arrow.moveTo(tipX, center.y());
        arrow.lineTo(baseX, center.y() - 9);
        arrow.lineTo(baseX, center.y() + 9);
        arrow.closeSubpath();

        painter.setBrush(QColor(160, 64, 255));
        painter.setPen(QPen(QColor(107, 33, 168), 1.5));
        painter.drawPath(arrow);
    }
}

inline QString navButtonStyle()
{
    return QStringLiteral(
        "QPushButton {"
        "  background-color: #4B5563;"
        "  color: #FFFFFF;"
        "  font-size: 15px;"
        "  font-weight: 700;"
        "  border: 1px solid #374151;"
        "  border-radius: 10px;"
        "  padding: 8px 22px;"
        "}"
        "QPushButton:hover {"
        "  background-color: #374151;"
        "}"
        "QPushButton:pressed {"
        "  background-color: #1F2937;"
        "}"
    );
}

inline QString scoreHudStyle()
{
    return QStringLiteral(
        "QPlainTextEdit {"
        "  background-color: rgba(255, 255, 255, 0.58);"
        "  color: #0F172A;"
        "  border: 1px solid rgba(28, 77, 141, 0.22);"
        "  border-radius: 12px;"
        "  padding: 6px 14px;"
        "  font-size: 15px;"
        "  font-weight: 700;"
        "}"
    );
}

inline QString canvasFrameStyle()
{
    return QStringLiteral(
        "QWidget#treeCanvas {"
        "  background-color: rgba(255, 255, 255, 0.24);"
        "  border: 1px solid rgba(28, 77, 141, 0.16);"
        "  border-radius: 18px;"
        "}"
    );
}

} // namespace UiStyle

#endif // UISTYLE_H
