# Contributing Guidelines

## 1. Fork the Repository
Click the **Fork** button at the top right of this page to create your own copy.

## 2. Clone Your Fork
```bash
git clone https://github.com/<your-username>/Assignment_2.git
cd Assignment_2
```

## 3. Create a Branch
```bash
git checkout -b feat/<topic>
```
Example: `git checkout -b feat/deck-module`

## 4. Make Your Changes
Follow the project’s coding style and module guidelines.

## 5. Commit and Push
```bash
git add .
git commit -m "feat(deck): implement deck_push_top"
git push origin feat/<topic>
```

## 6. Open a Pull Request
Go to your fork on GitHub → click **Compare & pull request** → choose the base repo `DanyloOleshchenko/Assignment_2` and branch `main`.

## 7. Wait for Review
The team lead will review your PR, comment if necessary, and merge once approved.

---

### Code Style
- C17, K&R format (4 spaces, no tabs)
- No global mutable variables
- Use `snake_case` for functions and variables
- Use Doxygen comments in headers (`@brief`, `@param`, `@return`)
- Check build before opening PR

### Branch Naming Convention
- `feat/<topic>` — new features
- `fix/<topic>` — bug fixes
- `docs/<topic>` — documentation updates
- `refactor/<topic>` — internal refactors

### Commit Message Format
```
<type>(<scope>): <short description>
```
Examples:
- `feat(deck): implement deck_fill_packs`
- `fix(io): handle invalid input correctly`
- `docs(readme): update contribution steps`
