# Git 基础操作练习

## 作业内容

本次练习完成了 Git 仓库的基本操作，包括查看仓库状态、创建学习笔记、添加文件到暂存区、提交文件、配置 `.gitignore`、创建和切换分支、修改分支内容、合并分支以及查看提交记录。

## 完成的 Git 操作

1. 使用 `git status` 查看仓库状态。
2. 创建 `git-practice/notes/git-practice.md` 学习笔记。
3. 使用 `git add` 将学习笔记添加到暂存区。
4. 使用 `git commit` 提交学习笔记。
5. 创建并提交根目录下的 `.gitignore` 文件。
6. 使用 `git switch -c git-practice` 创建并切换到练习分支。
7. 在练习分支中补充 Git 分支相关学习内容并提交。
8. 切换回 `main` 分支并合并 `git-practice` 分支。
9. 使用 `git log --oneline --decorate --graph` 查看提交记录。

## Commit message

本次练习至少包含以下提交：

- `docs: 添加 Git 练习笔记`
- `chore: 添加 Git 忽略规则`
- `docs: 补充 Git 分支学习笔记`
- `docs: 记录 Git 分支合并过程`

## 分支创建和合并过程

先在 `main` 分支完成学习笔记和 `.gitignore` 的提交，然后执行：

```bash
git switch -c git-practice
```

在 `git-practice` 分支中补充分支、切换和合并相关内容，并提交修改。之后执行：

```bash
git switch main
git merge git-practice
```

最终，`git-practice` 分支中的学习笔记修改已经合并到 `main` 分支。

## .gitignore 规则

本次 `.gitignore` 中添加了以下规则：

```gitignore
node_modules/
dist/
.env
*.log
```

这些规则用于忽略 Node.js 依赖目录、构建输出目录、环境变量文件和日志文件。

## 本次练习的收获

通过本次练习，我理解了工作区、暂存区和本地仓库的区别，掌握了从查看状态到暂存、提交的完整流程，也学会了使用 `.gitignore` 忽略不需要提交的文件。通过创建和合并分支，我进一步理解了分支在功能开发、问题修复和多人协作中的作用。
