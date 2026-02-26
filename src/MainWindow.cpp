#include "MainWindow.h"
#include "CanvasView.h"
#include "CanvasScene.h"
#include "EditorState.h"
#include "Commands.h"
#include "GroupShape.h"
#include <QVBoxLayout>
#include <QStatusBar>
#include <QMenuBar>
#include <QApplication>
#include <QMessageBox>
#include <QDockWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), m_connectedShape(nullptr)
{
    setupUi();
    
    connect(m_scene, &QGraphicsScene::selectionChanged, this, &MainWindow::onSelectionChanged);
    connect(m_scene->undoStack(), &QUndoStack::indexChanged, this, &MainWindow::onSelectionChanged);
}

MainWindow::~MainWindow()
{
    qDeleteAll(m_clipboard);
}

void MainWindow::setupUi()
{
    resize(1024, 768);
    setWindowTitle("矢量图形编辑器 (Qt 6 Design Patterns)");

    m_scene = new CanvasScene(this);
    m_view = new CanvasView(m_scene, this);

    setCentralWidget(m_view);

    createActions();
    createToolBars();
    createStatusBar();
}

void MainWindow::createActions()
{
    m_actionUndo = new QAction(QIcon::fromTheme("edit-undo"), "撤销", this);
    m_actionUndo->setShortcut(QKeySequence::Undo);
    connect(m_actionUndo, &QAction::triggered, this, &MainWindow::onUndo);
    
    m_actionRedo = new QAction(QIcon::fromTheme("edit-redo"), "重做", this);
    m_actionRedo->setShortcut(QKeySequence::Redo);
    connect(m_actionRedo, &QAction::triggered, this, &MainWindow::onRedo);

    m_actionCopy = new QAction(QIcon::fromTheme("edit-copy"), "复制", this);
    m_actionCopy->setShortcut(QKeySequence::Copy);
    connect(m_actionCopy, &QAction::triggered, this, &MainWindow::onCopy);

    m_actionPaste = new QAction(QIcon::fromTheme("edit-paste"), "粘贴", this);
    m_actionPaste->setShortcut(QKeySequence::Paste);
    connect(m_actionPaste, &QAction::triggered, this, &MainWindow::onPaste);

    m_actionDelete = new QAction(QIcon::fromTheme("edit-delete"), "删除", this);
    m_actionDelete->setShortcut(QKeySequence::Delete);
    connect(m_actionDelete, &QAction::triggered, this, &MainWindow::onDelete);

    m_actionGroup = new QAction("组合", this);
    m_actionGroup->setShortcut(QKeySequence("Ctrl+G"));
    connect(m_actionGroup, &QAction::triggered, this, &MainWindow::onGroup);

    m_actionUngroup = new QAction("取消组合", this);
    m_actionUngroup->setShortcut(QKeySequence("Ctrl+Shift+G"));
    connect(m_actionUngroup, &QAction::triggered, this, &MainWindow::onUngroup);

    m_actionRotateCW = new QAction("顺时针旋转", this);
    connect(m_actionRotateCW, &QAction::triggered, this, &MainWindow::onRotateCW);

    m_actionRotateCCW = new QAction("逆时针旋转", this);
    connect(m_actionRotateCCW, &QAction::triggered, this, &MainWindow::onRotateCCW);

    m_toolGroup = new QActionGroup(this);
    connect(m_toolGroup, &QActionGroup::triggered, this, &MainWindow::onActionTriggered);
    
    m_actionSelect = new QAction("选择", this);
    m_actionSelect->setCheckable(true);
    m_actionSelect->setChecked(true);
    m_toolGroup->addAction(m_actionSelect);

    m_actionDrawCircle = new QAction("圆形", this);
    m_actionDrawCircle->setCheckable(true);
    m_toolGroup->addAction(m_actionDrawCircle);

    m_actionDrawRect = new QAction("矩形", this);
    m_actionDrawRect->setCheckable(true);
    m_toolGroup->addAction(m_actionDrawRect);

    m_actionDrawLine = new QAction("直线", this);
    m_actionDrawLine->setCheckable(true);
    m_toolGroup->addAction(m_actionDrawLine);

    m_actionDrawTriangle = new QAction("三角形", this);
    m_actionDrawTriangle->setCheckable(true);
    m_toolGroup->addAction(m_actionDrawTriangle);

    m_actionDrawDiamond = new QAction("菱形", this);
    m_actionDrawDiamond->setCheckable(true);
    m_toolGroup->addAction(m_actionDrawDiamond);

    m_actionDrawStar = new QAction("五角星", this);
    m_actionDrawStar->setCheckable(true);
    m_toolGroup->addAction(m_actionDrawStar);

    m_actionDrawDoubleWinding = new QAction("双绕组", this);
    m_actionDrawDoubleWinding->setCheckable(true);
    m_toolGroup->addAction(m_actionDrawDoubleWinding);

    m_actionFormatPainter = new QAction("格式刷", this);
    m_actionFormatPainter->setCheckable(true);
    m_toolGroup->addAction(m_actionFormatPainter);
}

void MainWindow::createToolBars()
{
    QToolBar *editToolBar = addToolBar("编辑");
    editToolBar->addAction(m_actionUndo);
    editToolBar->addAction(m_actionRedo);
    editToolBar->addSeparator();
    editToolBar->addAction(m_actionCopy);
    editToolBar->addAction(m_actionPaste);
    editToolBar->addAction(m_actionDelete);
    editToolBar->addSeparator();
    editToolBar->addAction(m_actionGroup);
    editToolBar->addAction(m_actionUngroup);
    editToolBar->addSeparator();
    editToolBar->addAction(m_actionRotateCCW);
    editToolBar->addAction(m_actionRotateCW);

    QToolBar *drawingToolBar = addToolBar("绘图");
    drawingToolBar->addAction(m_actionSelect);
    drawingToolBar->addAction(m_actionDrawCircle);
    drawingToolBar->addAction(m_actionDrawRect);
    drawingToolBar->addAction(m_actionDrawLine);
    drawingToolBar->addAction(m_actionDrawTriangle);
    drawingToolBar->addAction(m_actionDrawDiamond);
    drawingToolBar->addAction(m_actionDrawStar);
    drawingToolBar->addAction(m_actionDrawDoubleWinding);
    drawingToolBar->addSeparator();
    drawingToolBar->addAction(m_actionFormatPainter);

    QToolBar *propToolBar = addToolBar("属性");
    propToolBar->addWidget(new QLabel(" 线宽: ", this));
    m_lineWidthSpin = new QSpinBox(this);
    m_lineWidthSpin->setRange(1, 20);
    connect(m_lineWidthSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::onWidthChanged);
    propToolBar->addWidget(m_lineWidthSpin);
    
    propToolBar->addWidget(new QLabel(" 边框: ", this));
    m_colorCombo = new QComboBox(this);
    m_colorCombo->addItem("黑色", QColor(Qt::black));
    m_colorCombo->addItem("红色", QColor(Qt::red));
    m_colorCombo->addItem("蓝色", QColor(Qt::blue));
    m_colorCombo->addItem("绿色", QColor(Qt::green));
    m_colorCombo->addItem("黄色", QColor(Qt::yellow));
    connect(m_colorCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onColorChanged);
    propToolBar->addWidget(m_colorCombo);

    propToolBar->addSeparator();
    
    m_fillCheckBox = new QCheckBox("填充", this);
    connect(m_fillCheckBox, &QCheckBox::stateChanged, this, &MainWindow::onFillStateChanged);
    propToolBar->addWidget(m_fillCheckBox);

    propToolBar->addWidget(new QLabel(" 颜色: ", this));
    m_fillColorCombo = new QComboBox(this);
    m_fillColorCombo->addItem("白色", QColor(Qt::white));
    m_fillColorCombo->addItem("红色", QColor(Qt::red));
    m_fillColorCombo->addItem("蓝色", QColor(Qt::blue));
    m_fillColorCombo->addItem("绿色", QColor(Qt::green));
    m_fillColorCombo->addItem("黄色", QColor(Qt::yellow));
    connect(m_fillColorCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onFillColorChanged);
    propToolBar->addWidget(m_fillColorCombo);

    // Info dock or widget
    QDockWidget *infoDock = new QDockWidget("图形信息", this);
    infoDock->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);
    m_infoText = new QTextEdit(infoDock);
    m_infoText->setReadOnly(true);
    infoDock->setWidget(m_infoText);
    addDockWidget(Qt::RightDockWidgetArea, infoDock);
}

void MainWindow::createStatusBar()
{
    statusBar()->showMessage("就绪");
}

void MainWindow::onUndo() 
{
    m_scene->undoStack()->undo();
    statusBar()->showMessage("撤销操作");
}

void MainWindow::onRedo() 
{
    m_scene->undoStack()->redo();
    statusBar()->showMessage("重做操作");
}

void MainWindow::onCopy() 
{
    qDeleteAll(m_clipboard);
    m_clipboard.clear();
    
    foreach (QGraphicsItem *item, m_scene->selectedItems()) {
        Shape *shape = dynamic_cast<Shape*>(item);
        if (shape) {
            m_clipboard.append(shape->clone());
        }
    }
    statusBar()->showMessage(QString("复制了 %1 个图形").arg(m_clipboard.size()));
}

void MainWindow::onPaste() 
{
    if (m_clipboard.isEmpty()) return;
    
    m_scene->clearSelection();
    m_scene->undoStack()->beginMacro("粘贴");
    
    // Determine paste position
    QPointF pastePos;
    
    if (m_scene->hasLastClick()) {
        pastePos = m_scene->lastClickPos();
        m_scene->consumeLastClick();
        m_lastPastePos = pastePos;
    } else {
        // No fresh click, use last paste pos + offset, or default
        if (!m_lastPastePos.isNull()) {
            pastePos = m_lastPastePos + QPointF(20, 20);
        } else {
            // Default: slightly offset from original
             pastePos = QPointF(0,0); // Will be calculated relative to center below
        }
        m_lastPastePos = pastePos;
    }
    
    // Calculate center of clipboard items
    QPointF clipboardCenter;
    if (!m_clipboard.isEmpty()) {
        QRectF bounds;
        foreach (Shape *shape, m_clipboard) {
            QRectF itemBounds = shape->boundingRect();
            itemBounds.translate(shape->pos());
            if (bounds.isNull()) bounds = itemBounds;
            else bounds = bounds.united(itemBounds);
        }
        clipboardCenter = bounds.center();
    }
    
    // If pastePos is (0,0) [meaning it was null/default logic falling back], we might want to offset from center
    // But let's refine the logic:
    // If we have a target pastePos (from click or offset), we want the CENTER of the pasted group to be there.
    // Or top-left? User usually expects click = center or top-left.
    // Let's assume click = top-left of the bounding box? Or center?
    // "paste at mouse click location" -> usually center is safer, or top-left.
    // Let's go with Center for now as it's more intuitive for "placing".
    
    // However, if we just calculated pastePos as "last + 20,20", we want the new center to be old center + 20,20.
    
    if (pastePos.isNull() && m_lastPastePos.isNull()) {
         // First paste without click -> Offset from original position
         // We can just use the original positions + 20,20
         pastePos = clipboardCenter + QPointF(20, 20);
         m_lastPastePos = pastePos;
    }

    foreach (Shape *shape, m_clipboard) {
        Shape *newShape = shape->clone(); 
        
        // Calculate offset from center
        QPointF offsetFromCenter = shape->pos() - clipboardCenter;
        newShape->setPos(pastePos + offsetFromCenter);
        
        m_scene->undoStack()->push(new AddShapeCommand(m_scene, newShape));
        newShape->setSelected(true);
    }
    
    m_scene->undoStack()->endMacro();
    statusBar()->showMessage("粘贴图形");
}

void MainWindow::onDelete() 
{
    QList<QGraphicsItem*> items = m_scene->selectedItems();
    if (!items.isEmpty()) {
        m_scene->undoStack()->push(new DeleteShapeCommand(m_scene, items));
        statusBar()->showMessage("删除图形");
    }
}

void MainWindow::onGroup() 
{
    QList<QGraphicsItem*> items = m_scene->selectedItems();
    if (items.size() > 1) {
        m_scene->undoStack()->push(new GroupCommand(m_scene, items));
        statusBar()->showMessage("组合图形");
    }
}

void MainWindow::onUngroup() 
{
    QList<QGraphicsItem*> items = m_scene->selectedItems();
    if (items.size() == 1) {
        GroupShape *group = dynamic_cast<GroupShape*>(items.first());
        if (group) {
            m_scene->undoStack()->push(new UngroupCommand(m_scene, group));
            statusBar()->showMessage("取消组合");
        }
    }
}

void MainWindow::onActionTriggered(QAction *action)
{
    if (action == m_actionSelect) {
        m_scene->setEditorState(new SelectState(m_scene));
        statusBar()->showMessage("选择模式");
    } else if (action == m_actionDrawCircle) {
        m_scene->setEditorState(new DrawState(m_scene, new CircleFactory()));
        statusBar()->showMessage("绘制圆形");
    } else if (action == m_actionDrawRect) {
        m_scene->setEditorState(new DrawState(m_scene, new RectangleFactory()));
        statusBar()->showMessage("绘制矩形");
    } else if (action == m_actionDrawLine) {
        m_scene->setEditorState(new DrawState(m_scene, new LineFactory()));
        statusBar()->showMessage("绘制直线");
    } else if (action == m_actionDrawTriangle) {
        m_scene->setEditorState(new DrawState(m_scene, new TriangleFactory()));
        statusBar()->showMessage("绘制三角形");
    } else if (action == m_actionDrawDiamond) {
        m_scene->setEditorState(new DrawState(m_scene, new DiamondFactory()));
        statusBar()->showMessage("绘制菱形");
    } else if (action == m_actionDrawStar) {
        m_scene->setEditorState(new DrawState(m_scene, new StarFactory()));
        statusBar()->showMessage("绘制五角星");
    } else if (action == m_actionDrawDoubleWinding) {
        m_scene->setEditorState(new DrawState(m_scene, new DoubleWindingFactory()));
        statusBar()->showMessage("绘制双绕组");
    } else if (action == m_actionFormatPainter) {
        QList<QGraphicsItem*> items = m_scene->selectedItems();
        if (items.size() == 1) {
            Shape *shape = dynamic_cast<Shape*>(items.first());
            if (shape) {
                m_scene->setEditorState(new FormatPaintState(m_scene, shape));
                statusBar()->showMessage("格式刷：请点击目标图形");
                return;
            }
        }
        m_actionSelect->setChecked(true);
        m_scene->setEditorState(new SelectState(m_scene));
        QMessageBox::warning(this, "格式刷", "请先选择一个源图形");
    }
}

void MainWindow::onSelectionChanged()
{
    // Disconnect previous
    if (m_connectedShape) {
        disconnect(m_connectedShape, &Shape::propertyChanged, this, &MainWindow::onShapePropertyChanged);
        m_connectedShape = nullptr;
    }

    QList<QGraphicsItem*> items = m_scene->selectedItems();
    if (items.size() == 1) {
        Shape *shape = dynamic_cast<Shape*>(items.first());
        if (shape) {
            m_connectedShape = shape;
            connect(m_connectedShape, &Shape::propertyChanged, this, &MainWindow::onShapePropertyChanged);
            
            // Update UI
            updateUiFromSelection();
        }
    }
    
    m_actionGroup->setEnabled(items.size() > 1);
    bool isGroup = (items.size() == 1 && dynamic_cast<GroupShape*>(items.first()));
    m_actionUngroup->setEnabled(isGroup);
}

void MainWindow::onShapePropertyChanged()
{
    updateUiFromSelection();
}

void MainWindow::updateUiFromSelection()
{
    QString info;
    if (m_connectedShape) {
        m_lineWidthSpin->blockSignals(true);
        m_lineWidthSpin->setValue(m_connectedShape->strokeWidth());
        m_lineWidthSpin->blockSignals(false);
        
        m_colorCombo->blockSignals(true);
        int index = m_colorCombo->findData(m_connectedShape->strokeColor());
        if (index != -1) m_colorCombo->setCurrentIndex(index);
        m_colorCombo->blockSignals(false);

        m_fillCheckBox->blockSignals(true);
        m_fillCheckBox->setChecked(m_connectedShape->isFilled());
        m_fillCheckBox->blockSignals(false);

        m_fillColorCombo->blockSignals(true);
        int fillIndex = m_fillColorCombo->findData(m_connectedShape->fillColor());
        if (fillIndex != -1) m_fillColorCombo->setCurrentIndex(fillIndex);
        m_fillColorCombo->blockSignals(false);
        
        // Update Info Text
        info += "类型: ";
        switch (m_connectedShape->shapeType()) {
            case ShapeType::Circle: info += "圆形\n"; break;
            case ShapeType::Rectangle: info += "矩形\n"; break;
            case ShapeType::Line: info += "直线\n"; break;
            case ShapeType::Triangle: info += "三角形\n"; break;
            case ShapeType::Diamond: info += "菱形\n"; break;
            case ShapeType::Star: info += "五角星\n"; break;
            case ShapeType::DoubleWinding: info += "双绕组\n"; break;
            case ShapeType::Group: info += "组合\n"; break;
        }
        
        QPointF pos = m_connectedShape->pos();
        info += QString("位置: (%1, %2)\n").arg(pos.x(), 0, 'f', 1).arg(pos.y(), 0, 'f', 1);
        info += QString("旋转: %1°\n").arg(m_connectedShape->rotation(), 0, 'f', 1);
        info += QString("缩放: %1\n").arg(m_connectedShape->scale(), 0, 'f', 2);
        info += QString("线宽: %1\n").arg(m_connectedShape->strokeWidth());
        
        if (GroupShape *group = dynamic_cast<GroupShape*>(m_connectedShape)) {
            info += QString("包含图形数: %1\n").arg(group->shapes().size());
        }
    } else {
        info = "未选择图形";
    }
    m_infoText->setText(info);
}

void MainWindow::onColorChanged(int index)
{
    QColor color = m_colorCombo->itemData(index).value<QColor>();
    QList<Shape*> shapes;
    foreach (QGraphicsItem *item, m_scene->selectedItems()) {
        Shape *s = dynamic_cast<Shape*>(item);
        if (s) shapes.append(s);
    }
    
    if (!shapes.isEmpty()) {
        m_scene->undoStack()->push(new ChangeColorCommand(shapes, color, false));
    }
}

void MainWindow::onWidthChanged(int width)
{
    QList<Shape*> shapes;
    foreach (QGraphicsItem *item, m_scene->selectedItems()) {
        Shape *s = dynamic_cast<Shape*>(item);
        if (s) shapes.append(s);
    }
    
    if (!shapes.isEmpty()) {
        m_scene->undoStack()->push(new ChangeWidthCommand(shapes, width));
    }
}

void MainWindow::onFillColorChanged(int index)
{
    QColor color = m_fillColorCombo->itemData(index).value<QColor>();
    QList<Shape*> shapes;
    foreach (QGraphicsItem *item, m_scene->selectedItems()) {
        Shape *s = dynamic_cast<Shape*>(item);
        if (s) shapes.append(s);
    }
    
    if (!shapes.isEmpty()) {
        m_scene->undoStack()->push(new ChangeColorCommand(shapes, color, true));
    }
}

void MainWindow::onFillStateChanged(int state)
{
    bool filled = (state == Qt::Checked);
    QList<Shape*> shapes;
    foreach (QGraphicsItem *item, m_scene->selectedItems()) {
        Shape *s = dynamic_cast<Shape*>(item);
        if (s) shapes.append(s);
    }
    
    if (!shapes.isEmpty()) {
        m_scene->undoStack()->push(new ChangeFillStateCommand(shapes, filled));
    }
}

void MainWindow::onRotateCW()
{
    QList<QGraphicsItem*> items = m_scene->selectedItems();
    if (!items.isEmpty()) {
        m_scene->undoStack()->push(new RotateShapeCommand(items, 90));
        statusBar()->showMessage("顺时针旋转 90°");
        
        // Force update handles if we are in Select Mode
        if (m_actionSelect->isChecked()) {
             // Reset state to refresh handles
             // Or better, just trigger an update if the scene has a selection changed signal?
             // Selection changed signal is already connected.
             // But rotation doesn't change SELECTION, just properties.
             // We need to notify the state.
             
             // Cast state to SelectState? Or just re-set state?
             // Re-setting state is safe.
             m_scene->setEditorState(new SelectState(m_scene));
        }
    }
}

void MainWindow::onRotateCCW()
{
    QList<QGraphicsItem*> items = m_scene->selectedItems();
    if (!items.isEmpty()) {
        m_scene->undoStack()->push(new RotateShapeCommand(items, -90));
        statusBar()->showMessage("逆时针旋转 90°");
        
        if (m_actionSelect->isChecked()) {
             m_scene->setEditorState(new SelectState(m_scene));
        }
    }
}
