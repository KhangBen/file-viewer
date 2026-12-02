# Project GitHub Workflow Guide
## 1. Initial Setup (Do This First)

#### Step 1: Clone the Repository
```bash
git clone https://github.com/KhangBen/file-viewer.git
cd file-viewer
```

#### Step 2: Make Sure You’re on main
```bash
git checkout main
```

#### Step 3: Pull Latest Changes
```bash
git pull origin main
```

## 2. Creating a New Branch (IMPORTANT)
⚠️ NEVER work directly on main
Create a branch using your initials + feature name:
```bash
git checkout -b ab-feature
```

Examples:\
git checkout -b initials-feature\
git checkout -b kh-factory-method

## 3. Working on Your Code
Make changes → then save your progress:
```bash
git add .
git commit -m "Describe what you did"
```


## 4. Push Your Branch to GitHub
First time pushing:
```bash
git push -u origin initials-feature
```

Examples:\
git push -u origin initials-feature\
git push -u origin kh-factory-method\

After first time pushing, use:
```bash
git push
```

## 5. Creating a Pull Request (PR)
Go to GitHub\
Click "Compare & Pull Request"\
Base: main\
Compare: your branch\
Add description of what you did\
Submit PR

## 6. Keeping Your Branch Updated
Before continuing work:
```bash
git checkout main
git pull origin main
git checkout initials-feature
git rebase main
```

## 7. Handling Conflicts
If conflicts happen:\
Fix code manually\
Then:
```bash
git add .
git rebase --continue
```

## 8. After PR is Merged
Delete your branch:\
Local:
```bash
git branch -d initials-feature
```

Remote:
```bash
git push origin --delete initials-feature
```

## Workflow Summary
main → create branch → work → commit → push → PR → merge → delete branch → repeat


## Goal
Keep the code:\
Clean\
Organized\
Easy to collaborate on


