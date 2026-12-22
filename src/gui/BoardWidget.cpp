// MEMBER 2
#include "BoardWidget.h"
#include <QMouseEvent>
#include <QPainter>
#include <algorithm>
#include <optional>

namespace {
constexpr int boardSize = 9;

struct BoardGeometry {
    // Nine pitches plus one pitch shared between the two margins.
    constexpr BoardGeometry(int width, int height)
        : pitch((std::min)(width, height) / (boardSize + 1.0)),
          gap(pitch / 6.0), side(pitch - gap),
          left((width - boardSize * pitch + gap) / 2.0),
          top((height - boardSize * pitch + gap) / 2.0) {}

    constexpr QRectF cell(int row, int col) const {
        return {left + col * pitch, top + row * pitch, side, side};
    }

    // The anchor is the top-left cell of the four touching an intersection.
    constexpr QRectF wall(int row, int col, MoveType type) const {
        const QRectF anchor = cell(row, col);
        const qreal length = 2 * side + gap;
        if (type == MoveType::HWall)
            return {anchor.left(), anchor.bottom(), length, gap};
        return {anchor.right(), anchor.top(), gap, length};
    }

    constexpr std::optional<Move> moveAt(QPointF pos) const {
        const QRectF last = cell(boardSize - 1, boardSize - 1);
        if (pos.x() < left || pos.y() < top || pos.x() >= last.right() || pos.y() >= last.bottom())
            return std::nullopt;

        // Use the painted cell boundaries even when the pitch is fractional.
        int col = 0, row = 0;
        while (col + 1 < boardSize && pos.x() >= cell(0, col + 1).left())
            ++col;
        while (row + 1 < boardSize && pos.y() >= cell(row + 1, 0).top())
            ++row;

        const QRectF tile = cell(row, col);
        const bool vertical = pos.x() >= tile.right();
        const bool horizontal = pos.y() >= tile.bottom();
        if (vertical && horizontal)
            return std::nullopt;  // A crossing alone does not specify an orientation.
        if (!vertical && !horizontal)
            return Move{MoveType::Pawn, row, col};

        // Snap along the gap to the nearest intersection, including the outer half-tiles.
        if (horizontal) {
            const int anchor = pos.x() < tile.center().x() ? col - 1 : col;
            return Move{MoveType::HWall, row, std::clamp(anchor, 0, boardSize - 2)};
        }
        const int anchor = pos.y() < tile.center().y() ? row - 1 : row;
        return Move{MoveType::VWall, std::clamp(anchor, 0, boardSize - 2), col};
    }

    qreal pitch, gap, side, left, top;
};

// Check centering and the last legal wall anchors even in Release builds.
static_assert(BoardGeometry(800, 600).cell(4, 4).center() == QPointF(400, 300));
static_assert(BoardGeometry(600, 600).wall(7, 7, MoveType::HWall) == QRectF(455, 505, 110, 10));
static_assert(BoardGeometry(600, 600).wall(7, 7, MoveType::VWall) == QRectF(505, 455, 10, 110));

constexpr BoardGeometry testGrid(600, 600);
static_assert(!testGrid.moveAt({34, 60}) && !testGrid.moveAt({565, 60}));
static_assert(!testGrid.moveAt({90, 90}));
static_assert(testGrid.moveAt({300, 480})->type == MoveType::Pawn);
static_assert(testGrid.moveAt({560, 90})->type == MoveType::HWall);
static_assert(testGrid.moveAt({560, 90})->col == 7);
static_assert(testGrid.moveAt({90, 560})->type == MoveType::VWall);
static_assert(testGrid.moveAt({90, 560})->row == 7);

void drawGrid(QPainter& painter, const BoardGeometry& grid) {
    const QColor frame(39, 64, 80);
    const QColor channel(19, 39, 54);
    const QColor tileEdge(183, 157, 120);
    const QColor tileFace(244, 227, 195);
    const qreal rim = grid.gap * 1.8;
    const QRectF area(grid.cell(0, 0).topLeft(),
                      grid.cell(boardSize - 1, boardSize - 1).bottomRight());
    painter.setPen(Qt::NoPen);
    painter.setBrush(frame);
    painter.drawRoundedRect(area.adjusted(-rim, -rim, rim, rim), rim, rim);
    painter.setBrush(channel);
    painter.drawRoundedRect(area.adjusted(-grid.gap, -grid.gap, grid.gap, grid.gap),
                            grid.gap, grid.gap);

    const qreal radius = grid.gap * 0.55;
    for (int row = 0; row < boardSize; ++row) {
        for (int col = 0; col < boardSize; ++col) {
            const QRectF tile = grid.cell(row, col);
            painter.setBrush(tileEdge);
            painter.drawRoundedRect(tile, radius, radius);
            painter.setBrush(tileFace);
            painter.drawRoundedRect(tile.adjusted(0, 0, 0, -grid.gap * 0.25), radius, radius);
        }
    }
}

void drawWalls(QPainter& painter, const BoardGeometry& grid, const GameState& state) {
    const QColor wallFace(255, 185, 58);
    const QColor wallOutline(85, 50, 15);
    const qreal radius = grid.gap * 0.3;
    const qreal stroke = grid.gap * 0.14;
    painter.setPen(QPen(wallOutline, stroke));
    painter.setBrush(wallFace);
    auto drawWall = [&](const QRectF& bounds) {
        // Keep the outline inside the gap so it never covers a tile.
        const qreal inset = stroke / 2;
        painter.drawRoundedRect(bounds.adjusted(inset, inset, -inset, -inset), radius, radius);
    };
    for (int row = 0; row < boardSize - 1; ++row) {
        for (int col = 0; col < boardSize - 1; ++col) {
            if (state.hWalls[row][col])
                drawWall(grid.wall(row, col, MoveType::HWall));
            if (state.vWalls[row][col])
                drawWall(grid.wall(row, col, MoveType::VWall));
        }
    }
}

void drawPawns(QPainter& painter, const BoardGeometry& grid, const GameState& state) {
    const QColor players[] = {QColor(0, 103, 98), QColor(171, 52, 40)};
    QFont font = painter.font();
    font.setBold(true);
    font.setPixelSize(qRound(grid.side * 0.4));
    painter.setFont(font);

    const qreal radius = grid.side * 0.39;
    for (int player = 0; player < 2; ++player) {
        const QRectF tile = grid.cell(state.row[player], state.col[player]);
        painter.setPen(Qt::NoPen);
        painter.setBrush(players[player].darker(155));
        painter.drawEllipse(tile.center() + QPointF(0, grid.gap * 0.25), radius, radius);
        painter.setBrush(players[player]);
        painter.drawEllipse(tile.center(), radius, radius);
        painter.setPen(Qt::white);
        painter.drawText(tile, Qt::AlignCenter, QString::number(player + 1));
    }
}
} // namespace

void BoardWidget::paintEvent(QPaintEvent*) {
    const BoardGeometry grid(width(), height());
    const GameState& state = controller->state();
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), QColor(13, 28, 40));
    drawGrid(painter, grid);
    drawWalls(painter, grid, state);
    // TODO M2: valid-move highlights (Rules::pawnMoves) and wall preview.
    drawPawns(painter, grid, state);
}
void BoardWidget::mousePressEvent(QMouseEvent* e) {
    // QWidget can forward a double-click to this handler as a second press.
    if (e->type() != QEvent::MouseButtonPress || e->button() != Qt::LeftButton)
        return;

    const BoardGeometry grid(width(), height());
    if (const auto move = grid.moveAt(e->position()))
        controller->humanMove(*move);
    // TODO M2: report rejected attempts alongside the move and wall feedback.
}
void BoardWidget::mouseMoveEvent(QMouseEvent* e) {
    // TODO M2: set preview and call update().
    (void)e;
}
