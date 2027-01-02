@page fastregexp Readme
@ingroup fastregexp

Faster drop-in versions of the base game's `RegExpMatch()`, `RegExpIterate()` and `RegExpReplace()`, using
[Boost.Regex](https://www.boost.org/doc/libs/release/libs/regex/) with a cache of compiled expressions.

## Why

The base game functions use the C++ standard library's `std::regex` and compile the expression on every call. Compiling is
most of the cost, and expressions with bracket expressions (`[...]`, `\d`, `\s`, `\w`) are the slowest to compile: about
10-35 µs a call against 1-3 µs for the work itself. This plugin compiles each expression once and keeps it, so a call
with an expression used before costs well under a microsecond to a few microseconds.

| Expression (10,000 calls, same input) | std::regex, compiled each call | FastRegExp, cached |
| --- | ---: | ---: |
| `^[A-Za-z0-9]*$` | 9.7 µs | 0.17 µs |
| `[", .:-]` | 13.5 µs | 0.64 µs |
| `\B(?=(\d{3})+(?!\d))` | 25.7 µs | 2.4 µs |
| `[*\[\]()][^*\[\]()]*[*\[\]()]` | 36.2 µs | 0.40 µs |

(Measured outside the game; the times of the base game functions in a script were within 10% of the std::regex column.)

## Usage

Replace `RegExpMatch` with `NWNX_FastRegExp_Match`, `RegExpIterate` with `NWNX_FastRegExp_Iterate` and `RegExpReplace` with
`NWNX_FastRegExp_Replace`. The parameters, the flags (`REGEXP_*`, `REGEXP_MATCH_*`, `REGEXP_FORMAT_*`) and the results are the same:

- Match: the full match then each group (`""` for a group that took no part); `[]` for no match; json null with
  `JsonGetError()` set for an invalid expression. The expression is searched for, not matched against the whole string.
- Iterate: an array of such arrays, one per match.
- Replace: the new string, or `""` for an invalid expression. The replacement uses ECMAScript rules (`$&`, `$1`-`$99`, `` $` ``, `$'`,
  `$$`; a backslash is literal), or sed rules with `REGEXP_FORMAT_SED` (`&`, `\1`-`\9`).

```c
#include "nwnx_fastregexp"

int IsAlphanumeric(string s)
{
    return JsonGetLength(NWNX_FastRegExp_Match("^[A-Za-z0-9]*$", s)) > 0;
}
```

## Environment Variables

| Variable Name | Type | Default | Notes |
| --- | :---: | :---: | --- |
| `NWNX_FASTREGEXP_CACHE_SIZE` | int | 256 | How many compiled expressions to keep (least recently used dropped first). 0 turns the cache off. |

`NWNX_FastRegExp_SetCacheSize()`, `NWNX_FastRegExp_GetCacheSize()` and `NWNX_FastRegExp_ClearCache()` change and inspect the cache at run time.

## Differences from the base game functions

Checked against the base game (build 8193.37) by `nwnx_fastrgx_t` and a set of cases against `std::regex`:

- **Text above character 127.** Match and Iterate convert each result to UTF-8 as `JsonString()` does, so
  `JsonGetString()` gives back the script's text. The base game puts the bytes into the json unconverted: `JsonGetString()`
  doesn't give them back, and `JsonDump()` of such a result aborts the server.
- **More syntax is accepted.** An expression that is valid in the base game is meant to give the same result here.
  Some that are errors there also work, as Boost reads Perl syntax: look-behind (`(?<=...)`), named groups, possessive
  quantifiers, a back-reference before its group and the like.
- **Escapes are the base game's, not Perl's.** They are translated before the compile: `\v` is a vertical tab,
  `\uNNNN` a character (its low byte), and an escape with no meaning in the base game is the character itself (`\<`, `\a`, `\h`).
  Perl's `\A`, `\Z`, `\K`, `\Q...\E`, `\k<name>` and the like are therefore not available.
- **A quantifier after a quantifier** (`a*?{2}`, `a+*`) and an empty lookahead (`(?=)`) are errors here; the base game accepts
  them. With a `+` second (`a?+`, `a*+`, `a{2}+`) there is no error, but Boost reads a possessive quantifier, so the result can
  differ: `.?+` on `ab` matches `a` here and `ab` in the base game.
- **The other grammars** (`REGEXP_BASIC`, `REGEXP_EXTENDED`, `REGEXP_AWK`, `REGEXP_GREP`, `REGEXP_EGREP`) are read as ECMAScript, as
  the base game does: it adds ECMAScript to each of them. So `^` and `$` match only at the ends of the string, `.` doesn't match
  a line break, `a|ab` takes the first alternative and a line break doesn't separate alternatives. With `REGEXP_BASIC` and
  `REGEXP_GREP`, `\(` and `\)` also make a group and an interval is written `\{2\}`. The points above apply to these too.
- **Error text.** For an invalid expression the error is the base game's message for that kind of error (for example
  "Parenthesis is not closed."); the base game sometimes words a particular case differently.
- `.` does not match a form feed (`\f`) here; it does in the base game. (Neither matches `\n` or `\r`.)
- `REGEXP_MATCH_NOT_BOW`: `\b` doesn't match at the start of the string, but does later on. The base game finds no match at all.
- `REGEXP_MATCH_PREV_AVAIL`: `^` doesn't match at the start of the string, as in the base game. `\b` and `\B` there can differ: there
  is no character before a script string to read (the base game reads outside the string).

Building: Boost.Regex is header-only. The system's Boost headers (1.77 or later) are used if found; otherwise CMake
fetches Boost.Regex alone and uses it in standalone mode.
