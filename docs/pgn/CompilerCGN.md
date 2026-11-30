# Compiler from PGN -> Compact Game Notation (CGN)

## 1. Purpose

The compiler translates PGN into a compact binary format, working name **Compact Game Notation (CGN)**. Lexical and syntactic analysis check that the PGN is well-formed. Semantic analysis replays the game through the Chess Core to check that every move is legal and to resolve each move to its exact from-square and to-square.

CGN serves two goals:

- **Size Reduction** A move takes 2 bytes instead of the 3 to 7 characters it takes in PGN, and tag names are not stored at all.
- **Easier Loading** Every move is already resolved, so loading a game never needs to work out which piece a move like `Nd7` refers to.

## 2. PGN

### What it is

PGN (Portable Game Notation) is the standard text format for recording chess games. A game consists of tag pairs describing the game, followed by the moves in Standard Algebraic Notation (SAN), with optional comments, annotations, and variations.

### Example

```text
[Event "Example"]
[Site "?"]
[Date "2026.11.14"]
[Round "1"]
[White "Alice"]
[Black "Bob"]
[Result "1-0"]
[ECO "C23"]

1. e4 e5 2. Bc4 Nc6 3. Qh5 Nf6?? (3... g6 4. Qf3) 4. Qxf7# 1-0
```

### Definition in grammar formalism

G = (N, T, P, S)

N =

```text
{
  <PGN-database>,
  <PGN-game>,
  <tag-section>,
  <tag-pair>,
  <tag-name>,
  <tag-value>,
  <movetext-section>,
  <element-sequence>,
  <element>,
  <recursive-variation>,
  <game-termination>,
  <move-number-indication>,
  <dots>,
  <numeric-annotation-glyph>,
  <SAN-move>,
  <move-body>,
  <piece-move>,
  <pawn-move>,
  <castling>,
  <piece>,
  <disambiguation>,
  <capture>,
  <promotion>,
  <promotion-piece>,
  <check>,
  <suffix-annotation>,
  <square>,
  <file>,
  <rank>
}
```

T =

```text
{
  identifier, string, integer, comment   
  a, b, c, d, e, f, g, h                 files
  0, 1, 2, 3, 4, 5, 6, 7, 8              ranks and results
  K, Q, R, B, N                          pieces
  O, x, =, +, #, -                       castling, capture, promotion, check
  !, ?                                   suffix annotations
  [, ], (, ), ., $, /, *                 tag brackets, variation brackets, move numbers, NAGs, results
}
```

P =

Game structure:

```text
<PGN-database>        → <PGN-game> <PGN-database> | ε
<PGN-game>            → <tag-section> <movetext-section>
<tag-section>         → <tag-pair> <tag-section> | ε
<tag-pair>            → [ <tag-name> <tag-value> ]
<tag-name>            → identifier
<tag-value>           → string
<movetext-section>    → <element-sequence> <game-termination>
<element-sequence>    → <element> <element-sequence> | <recursive-variation> <element-sequence> | ε
<element>             → <move-number-indication> | <SAN-move> | <numeric-annotation-glyph> | comment
<recursive-variation> → ( <element-sequence> )
<game-termination>    → 1-0 | 0-1 | 1/2-1/2 | *
```

Move numbers and annotations:

```text
<move-number-indication>   → integer <dots>
<dots>                     → . <dots> | .
<numeric-annotation-glyph> → $ integer
```

SAN moves:

```text
<SAN-move>          → <move-body> <check> <suffix-annotation>
<move-body>         → <piece-move> | <pawn-move> | <castling>
<piece-move>        → <piece> <disambiguation> <capture> <square>
<pawn-move>         → <square> <promotion> | <file> x <square> <promotion>
<castling>          → O-O | O-O-O
<piece>             → K | Q | R | B | N
<disambiguation>    → <file> | <rank> | <square> | ε
<capture>           → x | ε
<promotion>         → = <promotion-piece> | ε
<promotion-piece>   → Q | R | B | N
<check>             → + | # | ε
<suffix-annotation> → ! | ? | !! | ?? | !? | ?! | ε
```

Basic symbols:

```text
<square> → <file> <rank>
<file>   → a | b | c | d | e | f | g | h
<rank>   → 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8
```

S = `<PGN-database>`

The four token terminals are recognised by the lexer and are not broken down further by the grammar:

| Token        | Regular expression        | Meaning                                                                          |
| ------------ | ------------------------- | -------------------------------------------------------------------------------- |
| `identifier` | `[A-Za-z][A-Za-z0-9_]*`   | A tag name, such as `Event` or `WhiteElo`                                        |
| `string`     | `"([^"\\]\|\\["\\])*"`    | A tag value in double quotes. Printable characters only; `"` and `\` are written as `\"` and `\\` |
| `integer`    | `[0-9]+`                  | A move number or NAG number                                                      |
| `comment`    | `\{[^}]*\}`               | Any text in braces, not containing `}`                                           |

## 3. CGN

### Structure

A file is zero or more games. Each game is a header, a starting position, and a move list: 

`File:`  
(  
`Header` - tags from PGN  
`Start` - start position (FEN)  
`Moves` - list of moves and variations  
)

#### Header

| Field    | Size    | Encoding                                                        |
| -------- | ------- | --------------------------------------------------------------- |
| Event    | varies  | String                                                          |
| Site     | varies  | String                                                          |
| Date     | 4 bytes | Year (2 bytes), month (1 byte), day (1 byte). `0` means unknown  |
| Round    | varies  | String                                                          |
| White    | varies  | String                                                          |
| Black    | varies  | String                                                          |
| Result   | 1 byte  | `00` in progress (`*`), `01` white wins, `02` black wins, `03` draw |
| Tags     | varies  | Zero or more extra tags, each `01` followed by two strings: name and value |
| End      | 1 byte  | `00`                                                            |

#### Start

| Bytes         | Meaning                        |
| ------------- | ------------------------------ |
| `00`          | Standard starting position     |
| `01` + string | Position given as a FEN string |

#### Moves

Every element of the move list is a 16-bit word. An element can be:

- a move 
- a control code.

```text
bit:  0 ... 5   6 ... 11   12  13   14  15
      from      to         type     promo
```

| Field   | Bits  | Values                                                          |
| ------- | ----- | --------------------------------------------------------------- |
| `from`  | 0–5   | Square index `rank * 8 + file`, so `a1` = 0, `h1` = 7, `a8` = 56, `h8` = 63 |
| `to`    | 6–11  | Square index, same as `from`                                    |
| `type`  | 12–13 | `00` normal, `01` promotion, `10` en passant, `11` castling     |
| `promo` | 14–15 | Promotion piece: `00` knight, `01` bishop, `10` rook, `11` queen. Ignored unless `type` is promotion |

Castling is stored as the king's move, for example `e1` to `g1`.

The moved piece, capture, check, and checkmate are not stored. The loader replays the moves, so it reads the moved piece from the board at the from-square, and computes the rest when applying the move.

**Control Codes**

A move with `from` = `to` = `a1` is never legal, so the lowest 12 bits are zero and only bits 12–15 vary. Those 16 values are reserved as control codes. The code is stored in bits 12–15 (`00`–`0F`):

| Bytes   | Meaning                                        | Followed by       |
| ------- | ---------------------------------------------- | ----------------- |
| `00 00` | End of the move list (end of the game)         | Nothing           |
| `00 10` | Start of a variation                           | Moves             |
| `00 20` | End of a variation                             | Nothing           |
| `00 30` | Annotation glyph (PGN `$n`, `!`, `??` and so on) | 1 byte: the glyph number |
| `00 40` | Comment                                        | A string          |

A variation is an alternative to the move directly before it, as in PGN. Variations can nest.

#### Example

The PGN game from section 2, in CGN:

```text
45 78 61 6D 70 6C 65 00           Event  "Example"
00                                Site   unknown
07 EA 0B 0E                       Date   2026-11-14
31 00                             Round  "1"
41 6C 69 63 65 00                 White  "Alice"
42 6F 62 00                       Black  "Bob"
01                                Result white wins
01 45 43 4F 00 43 32 33 00        Tag    "ECO" = "C23"
00                                end of header

00                                standard starting position

0C 07                             e2-e4
34 09                             e7-e5
85 06                             f1-c4
B9 0A                             b8-c6
C3 09                             d1-h5
7E 0B                             g8-f6
00 30 04                          annotation $4 (??)
00 10                             start of variation
B6 0B                               g7-g6
67 05                               h5-f3
00 20                             end of variation
67 0D                             h5-f7
00 00                             end of game
```


``1. e4 e5 2. Bc4 Nc6 3. Qh5 Nf6 4. Qxf7# 1-0`` is 43 bytes in PGN and 16 bytes in CGN.

### Translation scheme
