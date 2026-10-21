# lichen-cpp: Guidelines for Agent Use

## Writing and Revising Documents

Always replace old wording when revising documents or comments. Describe only how things work now and what to do. Do not write "This replaces the earlier approach" or "Previously this section said X." Leave comparisons with earlier designs out of READMEs, plans, specs, comments, and commit bodies. Decision histories such as ADRs, changelogs, and postmortems may discuss earlier choices.

Include reasons for an implementation only when they explain a constraint. Discuss alternatives with the developer while a decision is being made.

When writing:

- Use concrete nouns and verbs: "includes" rather than "carries", "provides" rather than "exposes". Keep technical terms when they make the meaning clearer.
- Delete sentences that repeat a heading, command, or nearby explanation. Remove comments that merely describe the next line of code.
- Put prerequisites before commands. Say where to run them and what each argument or environment variable selects. Break multi-step commands into separate blocks to make them easier to copy. Check paths and examples against the implementation.
- Distinguish what is intended from what has been tested. A successful build or evaluation does not prove that the result works.
- Keep each explanation in one place and link to it elsewhere.
- Use the serial (Oxford) comma: "words, images, and credits."
- In Markdown files, GitHub issues, pull request descriptions, and comments, put each paragraph and each list item on a single line. Do not wrap lines at a fixed width. Reflow an existing wrapped paragraph only when you revise it.

Use only ASCII characters in documentation and code comments. Write "section", "by", "->", "--" rather than Unicode symbols like `§`, `×`, `→`, `—`.

### Sentence Structure

Start with the actor and its verb. The actor is the component, program, or person that performs the action, never a condition, measurement, or data structure. A condition goes in an "if" or "when" clause, which may come first. Use the passive voice when the actor is unknown or unimportant, or when the thing acted on is the topic. Refer to other documents in the passive voice: "which is described in [Audio Packets]", not "which [Audio Packets] describes." Use short sentences. Define a term in its own sentence and avoid long chains of qualifications.

- Not "A low pack records a fault," but "If the quiet battery voltage falls below the shutoff threshold, the controller records a fault."
- Not "The registry marks the board as retired," but "The provisioning server marks the board as retired in the registry."

### Describing Code

Describe what code does for a reader who has not seen it, not how it is written. Reread each description without the code open, and rewrite any phrase that only makes sense with it open.

- Say what a value means, not the name of the variable that holds it. Not "the generation that the node plays," but "the generation currently being played."
- Give each condition or consequence its own sentence, rather than chaining a function's checks in the order it runs them. Not "It accepts packets only from the selected server, with the server's current epoch and the generation that the node plays, and copies each new buffer into a queue," but "Packets from any address other than the selected server's are discarded. So are packets stamped with an earlier epoch of the server's clock."
- Pair each action with what causes it. Not "The scheduler starts, stops, or switches generations," but "It starts the announced generation when nothing is playing, and stops playback when the server announces no stream."

### Word Choice

Avoid jargon terms such as "load-bearing." Use plainer words, such as "essential" or "critical," or better yet just state the consequence directly.

Use "codec" only for audio, video, images, or similar media formats.

Avoid "owns", "owned by", and "ownership" except for memory ownership in languages that define it, such as Rust, and for money, property, and rights such as copyright. Say what is actually meant: contains, declares, defines, runs, handles, decides, or is responsible for.

Avoid "holds" or "carries" to express containment. Be specific: use "contains", "communicates", etc.

"Hand-off" is not a noun. Name the thing, such as a channel or a queue, or use the verb form.

## Code Comments

Use few or no code comments. Prefer clear variable and function names. Add comments other than API documentation comments only when asked.

Public API comments (`/** */` blocks on header declarations) describe the API. Keep implementation plans, refactoring history, and internal process out of them. Describe the interface and its invariants, not how it works internally.

Describe a type at the level of its abstraction, not the particular cases it handles today, so that extending it does not require rewriting its comment. Document each case on the member that handles it.

Put struct member comments above the member. Start each with an `@brief` one-sentence summary. Do not use trailing `/**<` comments.

Do not add section-header comments. Describe structs, classes, and functions in their Doxygen comments. Separate functions with a blank line.

Use `//` for single-line comments outside public Doxygen documentation. An unavoidable comment inside an expression may use `/* ... */`.

## Code Style

Follow the formatting of the surrounding file.

Use single spaces between tokens. Do not align declarations, `=` signs, values, or comments with extra spaces.

Keep functions small and compose them from helpers.

In C and C++, write pointers as `float* foo`.

## Naming

Don't encode units in identifier names (e.g. use `timeout` instead of `timeoutMs`). State the unit in the doc comment.

## Git

Never `git add -A` or otherwise broadly stage. Leave staging and committing to the developer unless they explicitly ask. To verify moves or renames, use read-only inspection (`git status`, `git diff`, `ls`) rather than staging. If a rename must be recorded in the index, such as a moved directory or a submodule, stage only that specific path and say so.

Never directly author commit messages, even when prompted to. This is the responsibility of the developer.
