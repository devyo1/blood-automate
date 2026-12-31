<p align="center"><img src="assets/logo.svg" width="128" alt="A gear with a drop of blood in it"></p>

# blood-automate

Automate Windows programs by what they show. Write the steps in a text file; it finds the words on the screen, clicks, types and waits. It can take screenshots and post to Discord too. No coordinates, so it still works when windows move.

<p align="center"><img src="assets/demo.svg" width="960" alt="A macro fills in an order form: each step lights up while the pointer clicks, types and saves"></p>

It reads the screen with [blood-screen](https://github.com/devyo1/blood-screen) and uses the mouse and keyboard with [blood-input](https://github.com/devyo1/blood-input). Everything runs on your computer. Only `discord` steps use the network.

## Try it

You need [Blood](https://blood-lang.org) 0.0.28 and what it needs to build C code.

```sh
git clone https://github.com/devyo1/blood-automate.git
cd blood-automate
blood build command.main -o automate.exe
```

Open the demo form, and run the macro from another terminal:

```sh
powershell -ExecutionPolicy Bypass -File examples/order-form.ps1
./automate.exe run examples/order.macro "customer=Ada Lovelace" "note=Leave at the door"
```

| Command | What it does |
|---|---|
| `automate check FILE` | Finds mistakes without doing anything |
| `automate run FILE name=value` | Runs a macro. Ctrl+Alt+End stops it |
| `automate see "Notepad"` | Shows the text it can find in a program, to write macros with |

## Steps

| Step | What it does |
|---|---|
| `use "Notepad"` | Chooses a program by its name or window title, and brings it to the front |
| `click "Save"` | Waits up to 10 seconds for the text, then clicks it. Also `double click` and `right click` |
| `click 2nd "Edit"` | Picks one of several, counted from the top |
| `click 40 right of "Name:"` | Clicks beside text, in pixels. Also `left of`, `above` and `below` |
| `click "Later" if there` | Skips the step if the text isn't there right now |
| `type "Hello {name}"` | Types text. `{name}` comes from the command line; `{{` is a plain brace and `""` a quote |
| `press ctrl+s` | Presses keys, one after another: `press tab tab enter` |
| `scroll down 3` | Turns the wheel over the window |
| `wait for "Done" up to 2 minutes` | Waits until text appears |
| `wait until gone "Loading"` | Waits until text disappears |
| `wait 2 seconds` | Just waits |
| `screenshot` | Saves a picture of the program's window. `screenshot as "Order {name}"` names it |
| `full screenshot` | Saves a picture of the whole monitor |
| `discord "Order {name} is done"` | Posts a message to a Discord channel |
| `discord "Done" with screenshot` | With a picture of the window. Also `with full screenshot`, or just `discord screenshot` |
| `# note` | Is ignored |

Pictures are saved as PNG in the folder you run it from, and never replace a file.

## Discord

1. In Discord, open the channel's settings, then Integrations > Webhooks > New Webhook > Copy Webhook URL.
2. Put the link in the `DISCORD_WEBHOOK` environment variable, or give it as `discord=LINK`.
3. Use `discord` steps in a macro.

```powershell
$env:DISCORD_WEBHOOK = "https://discord.com/api/webhooks/..."
./automate.exe run done.macro
```

Anyone who has the link can post in that channel, so keep it out of macros you share. The link never shows in the output, and nothing is sent to any address that isn't a Discord webhook. If Discord wants fewer messages, it waits and tries again.

## What keeps it safe

- It only clicks and types while the chosen program, or one of its dialogs, is in front. If you switch to another window, it stops.
- Just before each click it checks which window is under the pointer.
- If text is in several places it stops instead of guessing. A button that says only `Save` wins over `Save as`.
- `screenshot` only takes the chosen program while it is in front. `full screenshot` takes everything on the monitor, so look at what else is open before you post one.
- At the first step that fails, it stops. Nothing after it is done.
- Ctrl+Alt+End stops it from any program. If that shortcut is taken, it won't start.

## Good to know

- The text reader makes mistakes. Don't let a macro alone decide about payments, deletions or anything else you can't undo.
- After a click that opens a new page, `wait for` something only the new page has. Otherwise the next step may find the old page's text.
- Values on the command line can be seen by other programs while it runs, so don't pass passwords.
- Windows only for now. Games and programs running as administrator may refuse it.

## From Blood

```sh
blood pkg add github:devyo1/blood-input@v0.4.0 --name input --caps Clock --allow-ffi
blood pkg add github:devyo1/blood-screen@v0.2.0 --name screen --caps Clock --allow-ffi
blood pkg add github:devyo1/blood-automate@v0.2.1 --name automate --caps Clock --allow-ffi
```

`automate.open_app`, `App.click`, `App.type_text`, `App.wait_for` and the rest do the same from code, and `Macro.parse` and `Macro.run` run a macro. Put `automate.stoppable` around them so the user can stop it. To run macros, provide `automate.Native`, `automate.Web.Live` and your own `automate.Album`, which decides where pictures go. `automate.send_discord` posts without a macro.

In tests, `provide { input.Fake, screen.Fake, std.sys.Clock.Test, automate.Fake }`: the real mouse never moves, and nothing is sent.

## License

[MIT](LICENSE). See [SECURITY.md](SECURITY.md) before using it for anything that matters.
