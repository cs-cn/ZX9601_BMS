---
name: skill-finder
description: Search, discover, evaluate and install high-quality AI agent skills from GitHub, skills.sh, and community catalogs. Use when the user asks to find, browse, compare, or install skills for Cursor, Claude, Codex, or other AI coding agents.
---

# Skill Finder

帮助从网络中精准定位、筛选并安装优质的 AI Agent Skill。

## 核心流程

1. **搜索** — 用 `npx skills find <keyword>` 搜索 skills.sh 索引，或直接浏览目录站点
2. **筛选** — 按星标数、更新频率、适用场景过滤
3. **安装** — 用 `npx skills add` 安装到项目或全局目录

## 搜索命令

```bash
# 搜索关键词（推荐，最精准）
npx skills find <keyword>

# 安装指定 skill（从 skills.sh 索引）
npx skills add <owner/repo> --skill <skill-name>

# 从 GitHub URL 安装
npx skills add https://github.com/<owner>/<repo> --skill <skill-name>

# 全局安装（~/.cursor/skills/）
npx skills add <owner/repo> --skill <skill-name> -g

# 查看已安装的 skills
npx skills list

# 卸载
npx skills remove <skill-name>
```

## 搜索策略

按需求类型选择关键词：

| 需求 | 关键词示例 |
|------|-----------|
| 嵌入式/C/固件 | `c, embedded, firmware, stm32, arm, microcontroller` |
| 代码质量/安全 | `security, code-review, testing, static-analysis` |
| 文档生成 | `readme, docs, docx, pdf, markdown` |
| 前端/UI | `react, vue, tailwind, css, design` |
| 数据库/后端 | `postgres, supabase, sqlite, api` |
| 云服务 | `aws, azure, vercel, firebase, kubernetes` |
| Git/版本控制 | `git, commit, pr, github-actions` |
| 数据处理 | `excel, csv, json, xlsx, data` |

## 精准定位技巧

- 组合关键词：`npx skills find "c firmware safety"` 或 `npx skills find "embedded stm32"`
- 先在 skills.sh (https://skills.sh) 上手动浏览，找到合适的仓库后再用 `npx skills add` 安装
- 查看 GitHub Topics：`cursor-skills`、`cursor-agents`、`agent-skill` 标签页
- 优先选择：星标多、近半年更新、有明确 description 的 skill

## 安装后

Skill 安装到 `.cursor/skills/` 后，Cursor 会自动发现并加载。告诉用户重启 Cursor 以使新 skill 生效。

## 参考资源

详见：
- [reference.md](reference.md) — 精选资源目录（网站/仓库/榜单）
- [examples.md](examples.md) — 使用场景示例
