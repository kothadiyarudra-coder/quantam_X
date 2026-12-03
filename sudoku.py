SIZE = 4
EMPTY = 0

PUZZLE = [
    [1, 2, 0, 0],
    [3, 4, 1, 2],
    [2, 1, 4, 3],
    [4, 3, 2, 1],
]


def is_valid_board(board):
    """Check that a partial 4x4 Sudoku has no rule violations."""
    if len(board) != SIZE or any(len(row) != SIZE for row in board):
        return False

    if any(value not in {0, 1, 2, 3, 4} for row in board for value in row):
        return False

    groups = []

    # Rows
    groups.extend(board)

    # Columns
    groups.extend(
        [[board[row][column] for row in range(SIZE)] for column in range(SIZE)]
    )

    # 2x2 boxes
    for box_row in (0, 2):
        for box_column in (0, 2):
            box = [
                board[row][column]
                for row in range(box_row, box_row + 2)
                for column in range(box_column, box_column + 2)
            ]
            groups.append(box)

    for group in groups:
        values = [value for value in group if value != EMPTY]
        if len(values) != len(set(values)):
            return False

    return True


def is_solved_board(board):
    """Check that the board is valid and contains no blanks."""
    return (
        is_valid_board(board)
        and all(EMPTY not in row for row in board)
    )