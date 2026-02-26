#include "CanvasScene.h"
#include "EditorState.h"
#include <QGraphicsSceneMouseEvent>
#include <QDebug>

CanvasScene::CanvasScene(QObject *parent)
    : QGraphicsScene(parent), m_state(nullptr)
{
    setSceneRect(0, 0, 800, 600);
    m_undoStack = new QUndoStack(this);
    // Default state
    m_state = new SelectState(this);
}

CanvasScene::~CanvasScene()
{
    if (m_state) delete m_state;
}

void CanvasScene::setEditorState(EditorState *state)
{
    if (m_state) {
        delete m_state;
    }
    m_state = state;
}

QUndoStack* CanvasScene::undoStack() const
{
    return m_undoStack;
}

void CanvasScene::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_lastClickPos = event->scenePos();
        m_hasLastClick = true;
    }

    if (m_state) {
        m_state->handleMousePress(event);
    } else {
        QGraphicsScene::mousePressEvent(event);
    }
}

void CanvasScene::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
{
    if (m_state) {
        m_state->handleMouseMove(event);
    } else {
        QGraphicsScene::mouseMoveEvent(event);
    }
}

void CanvasScene::mouseReleaseEvent(QGraphicsSceneMouseEvent *event)
{
    if (m_state) {
        m_state->handleMouseRelease(event);
    } else {
        QGraphicsScene::mouseReleaseEvent(event);
    }
}
