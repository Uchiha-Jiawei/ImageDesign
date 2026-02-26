#ifndef CANVASSCENE_H
#define CANVASSCENE_H

#include <QGraphicsScene>
#include <QUndoStack>

class EditorState;

class CanvasScene : public QGraphicsScene
{
    Q_OBJECT
public:
    CanvasScene(QObject *parent = nullptr);
    ~CanvasScene();

    void setEditorState(EditorState *state);
    QUndoStack* undoStack() const;
    
    QPointF lastClickPos() const { return m_lastClickPos; }
    bool hasLastClick() const { return m_hasLastClick; }
    void consumeLastClick() { m_hasLastClick = false; }

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent *event) override;

private:
    EditorState *m_state;
    QUndoStack *m_undoStack;
    QPointF m_lastClickPos;
    bool m_hasLastClick;
};

#endif // CANVASSCENE_H
