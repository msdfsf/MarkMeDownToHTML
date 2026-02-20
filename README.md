# MarkMeDownToHTML

Simple Markdown to HTML converter with support of TextMate grammars and themes for code highlighting.

## Note

This is a tool developed for personal use. As such, it prioritizes simplicity over strict compliance with every edge case of whatever official specification it may support. Until I need something, I chill.

---

## Usage

```bash
# Basic usage
MarkMeDownToHTML.exe <input.md> [options]

# Using auto-discovery
MarkMeDownToHTML.exe -target <prefix> [input.md] [options]
```

### Flags & Behavior

*   **`-theme_light`**: Enables the light theme variant.
*   **`-theme_dark`**: Enables the dark theme variant.
    *   If **both** are enabled, the output HTML includes a theme switcher.
    *   If no theme flags are provided, the **Light Theme** is used by default.
*   **`-tmg <files...>`**: A list of TextMate grammar JSON files. Supports multiple paths (e.g., `-tmg c.json js.json html.json`).
*   **`-tmt <files...>`**: A list of TextMate code theme JSON files. Supports a maximum of 2 files (one per variant).
*   **`-css <file>`**: Path to a custom CSS file.
    *   If not provided, a fallback is loaded from `assets` (the `assets` folder must be in the same directory as the executable).
    *   The `[data-theme='dark']` attribute can be used to toggle styles based on the active theme.
    *   If no header is generated, the `:root` variable `--no_header: 1` is set.
        *   *Example:* `padding: calc(var(--no_header, var(--header-height, 0)) + 2em) 1em;`
    *   Theme default background or foreground colors can be overridden by applying the `!important` flag to the `pre` tag.
        *   *Example:* `pre { background-color: #1a1a1a !important; color: #d4d4d4 !important; }`
*   **`-target <prefix>`**: Triggers **auto-discovery** in the current directory. The matching logic depends on the expected input:
    *   **Exact Match**: For single-file inputs (`.md`, `.css`), the filename must be exactly `<prefix>.<ext>`. 
        *   *Example:* If the prefix is `test`, it looks for `test.md`.
    *   **Prefix Match**: For list-based inputs (`.grammar.json`, `.theme.json`), the tool collects all files starting with the prefix.
        *   *Example:* If the prefix is `test`, it gathers `test.c.grammar.json`, `test.ada.grammar.json`, etc.
    *   **Priority**: Discovered files have lower priority and will not overwrite paths explicitly defined via CLI flags.
*   **`-out <name>`**: Sets the name of the generated HTML file. Defaults to `out.html`.
*   **`-title <string>`**: Sets a custom title to be displayed in the header.
*   **`-no_header`**: By default, a header is generated if two themes are active (to blanket theme switcher). This option forces the header to be disabled under any circumstance.

---

### Configuration File

A project-local `config.cfg` file can be used to pre-define CLI flags.
*   Flags defined in `config.cfg` can be overwritten by command-line arguments.
*   Since `-target` can be used in both the config and the CLI, files found via the CLI take precedence.

**Structure**: Each line represents a key-value pair separated by spaces. Names are identical to the flags (excluding the `-` prefix).

**Example `config.cfg`**:
```text
tmg grammars/c.json grammars/cpp.json
tmt themes/one-dark.json
out index.html
theme_dark
```

---

## Build

### Windows
If `gcc` is installed, one can use the provided batch file:
```bash
./build.bat
./build.bat debug
```

### Linux
Compile files, most likely.c ones.

---

## Stolen Software (aka Libraries Used)

- **Regex Engine**: [PCRE2](https://www.pcre.org/)
- **Markdown Parser**: [md4c](https://github.com/mity/md4c)
