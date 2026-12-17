#pragma once

#include <cstdio>

#include <QtWidgets/QWidget>
#include <QImage>
#include "proj.h"

class CharsetWidget : public QWidget
{
    Q_OBJECT

public:
    CharsetWidget() = delete;
	CharsetWidget(QWidget* parent);

    void SetTiles(Charset* tiles, Palette* palette);

    // <0 = none selected
    int leftTile() const {return mLeftTile;}
    int rightTile() const {return mRightTile;}
    // These don't emit 'changed' signals.
    void setLeftTile(int tile) {mLeftTile = tile; update();}
    void setRightTile(int tile) {mRightTile = tile; update();}
signals:
    void leftChanged(int newTile);
    void rightChanged(int newTile);
protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
//    void wheelEvent(QWheelEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
//    void resizeEvent(QResizeEvent *event) override;
    QSize sizeHint() const override;
private:
    QRect TileBound(int tile) const;
    void InitTiles();
    int PickTile(QPoint pos) const;

    Charset* mTiles{nullptr};
    Palette* mPalette{nullptr};

    // tile layout
    int mGridW{0};
    int mGridH{0};
    int mZoom{2};
    QImage mBacking;
    int mLeftTile{-1};
    int mRightTile{-1};
};


