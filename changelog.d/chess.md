##### New Plugins
- Chess: Chess games in plugin memory (legal moves, check, mate, the draw rules, FEN and PGN, using the vendored header-only chess-library) and engine moves from a user-installed Stockfish, computed on a worker thread and delivered by polling or the `NWNX_ON_CHESS_BESTMOVE` event.

##### New NWScript Functions
- Chess: NewGame(), EndGame(), MakeMove(), GetLegalMoves(), GetMoves(), GetFEN(), GetPGN(), GetStatus(), GetSideToMove(), GetPieceAt(), RequestBestMove(), GetBestMoveResult(), GetBestMoveState()
