# Changelog

## 0.2.1

- Screenshots wait up to a second for a window that is still opening, so it isn't caught half faded in.

## 0.2.0

- `screenshot` and `full screenshot` save a picture, with a name if you give one.
- `discord` posts a message, a picture or both to a channel through its webhook.
- Running macros from code now needs `Web` and `Album` as well. In tests, add `automate.Fake`.

## 0.1.0

- Macros in text files: `use`, `click`, `type`, `press`, `scroll` and `wait`, with `{names}` filled in when they run.
- The `automate` command runs and checks macros, and shows the text it can find in a program.
- It only acts while the chosen program is in front, stops instead of guessing, and Ctrl+Alt+End stops it.
