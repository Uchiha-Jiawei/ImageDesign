#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QToolBar>
#include <QActionGroup>
#include <QComboBox>
#include <QSpinBox>
#include <QLabel>
#include <QList>
#include <QCheckBox>
#include <QTextEdit>
#include "Shape.h"

class CanvasView;
class CanvasScene;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onUndo();
    void onRedo();
    void onCopy();
    void onPaste();
    void onDelete();
    void onGroup();
    void onUngroup();
    
    void onActionTriggered(QAction *action);
    void onSelectionChanged();
    void onColorChanged(int index);
    void onWidthChanged(int width);
    void onFillColorChanged(int index);
    void onFillStateChanged(int state);
    void onShapePropertyChanged(); // New slot for observer
    
    // Transform
    void onRotateCW();
    void onRotateCCW();

private:
    void setupUi();
    void createActions();
    void createToolBars();
    void createStatusBar();
    void updateUiFromSelection();

    CanvasScene *m_scene;
    CanvasView *m_view;

    // Actions
    QAction *m_actionUndo;
    QAction *m_actionRedo;
    QAction *m_actionCopy;
    QAction *m_actionPaste;
    QAction *m_actionDelete;
    QAction *m_actionGroup;
    QAction *m_actionUngroup;

    // Transform Actions
    QAction *m_actionRotateCW;
    QAction *m_actionRotateCCW;
    
    // Tools
    QActionGroup *m_toolGroup;
    QAction *m_actionSelect;
    QAction *m_actionDrawCircle;
    QAction *m_actionDrawRect;
    QAction *m_actionDrawLine;
    QAction *m_actionDrawTriangle;
    QAction *m_actionDrawDiamond;
    QAction *m_actionDrawStar;
    QAction *m_actionDrawDoubleWinding;

    // Format
    QAction *m_actionFormatPainter;
    
    // Properties widgets
    QComboBox *m_colorCombo;
    QSpinBox *m_lineWidthSpin;
    QComboBox *m_fillColorCombo;
    QCheckBox *m_fillCheckBox;
    QTextEdit *m_infoText; // Info display
    
    // Clipboard
    QList<Shape*> m_clipboard;
    
    // Observer
    Shape *m_connectedShape;
    QPointF m_lastPastePos;
};

#endif // MAINWINDOW_H
