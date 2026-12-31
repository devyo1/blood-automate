# Working on blood-automate

| File | What's in it |
|---|---|
| `automate.blood` | `App`: find, click, type and wait, with the safety checks |
| `macro.blood` | The macro language: parsing and running |
| `discord.blood` | Webhooks, the `Web` and `Album` services, and their fakes |
| `native/` | The C code that sends to the web |
| `command/` | The `automate` command |
| `examples/` | A demo form and a macro for it |

Check a change with `blood check`, `blood lint` and `blood test`. The tests use fakes and never move the real mouse.

- Never click or type without `check_front` and, for clicks, `check_place` just before it.
- Never print filled-in values. They may be private. The webhook link is a secret too, also in errors.
- Send only to addresses that pass `is_webhook`.
- Both `package.blood` files must name the same versions of `input` and `screen`.
