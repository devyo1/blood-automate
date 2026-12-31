# Security

## Reporting a problem

Open an [issue](https://github.com/devyo1/blood-automate/issues) saying that you found a security problem and how to reach you. Leave the details out, since issues are public.

Fixes go into the newest version. Older versions don't get them.

## What to know before using it

- A macro uses your mouse and keyboard and can do anything you can. Read macros from other people before running them.
- Values given on the command line can be seen by other programs. Don't pass passwords.
- The text reader makes mistakes. Keep a person in charge of payments, deletions and anything else that can't be undone.
- It uses the network only for `discord` steps, and sends only to Discord webhooks, over a checked secure connection. It keeps pictures of your screen only for `screenshot` steps.
- Anyone with a webhook link can post in its channel. If one gets out, delete the webhook in Discord.
- Blood is pre-alpha, and this package has had no independent security review.
