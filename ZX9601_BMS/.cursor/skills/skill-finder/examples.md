# Skill Finder — 使用示例

## 场景 1：搜索嵌入式相关技能

用户：「帮我找找有没有适合 STM32 固件开发的 skill」

```bash
npx skills find "embedded"
npx skills find "c firmware"
npx skills find "stm32 arm"
```

找到后安装（假设发现 `sickn33/antigravity` 中的 `systematic-debugging` 合适）：

```bash
npx skills add sickn33/antigravity --skill systematic-debugging
```

## 场景 2：批量浏览 skills.sh 热门技能

用户：「我想看看目前最流行的 skill 有哪些」

直接访问 https://skills.sh 排行榜，或运行：

```bash
npx skills find ""
```

（空关键词返回首页热门列表）

## 场景 3：为当前 BMS 项目安装专属技能

用户：「我想为 BMS 项目创建一个专属 skill，包含 Flash 操作和 RTC 的注意事项」

创建 `.cursor/skills/bms-embedded/SKILL.md`：

```markdown
---
name: bms-embedded
description: BMS 嵌入式开发专属技能。用于 ZX9601 BMS 固件项目，处理 STM32 Flash 读写、RTC 日志、错误状态管理、I2C 通信等。
---

# BMS 嵌入式开发

## Flash 写入规则
- 写入前必须 `FLASH_UnlockAllPages()`
- 写完后必须 `FLASH_LockAllPages()`
- 每 512 字节擦除一个 Page
- 错误日志区：0x8000 ~ 0xFFFF（共 32KB，2048 条记录）

## RTC 时间管理
- 使用 `RTC_GetDate()` 和 `RTC_GetTime()` 读取
- 小时键格式：Y<<24 | Mo<<16 | D<<8 | H
- 每次跨小时写入一条记录

## 错误状态
- `gBMS_ST` 故障码位域含义（详见 BMS.c）
- `ERR_num` 为 Flash 写入计数
```

## 场景 4：从 GitHub 仓库安装特定 skill

用户：「看到有人推荐 vercel-labs/skills 里的 frontend-design，想试试」

```bash
npx skills add vercel-labs/skills --skill frontend-design
```

## 场景 5：全局安装（所有项目可用）

用户：「我想在所有 Cursor 项目里都能用这个 skill」

```bash
npx skills add sickn33/antigravity --skill docx -g
```

## 场景 6：筛选并安装多个相关 skill

用户：「我想一次性装好几个测试相关的 skill」

```bash
npx skills add sickn33/antigravity --skill testing
npx skills add sickn33/antigravity --skill playwright-best-practices
npx skills add sickn33/antigravity --skill test-driven-development
```

## 场景 7：管理已安装的 skills

```bash
# 列出所有已安装的 skills
npx skills list

# 卸载不需要的
npx skills remove playwright-best-practices
```

## 场景 8：从 GitHub Topics 发现新技能

用户：「有没有更系统地浏览所有 Cursor skill 的方式？」

访问以下任一链接，手动筛选后用 `npx skills add` 安装：
- https://github.com/topics/cursor-skills
- https://github.com/topics/cursor-agents
- https://github.com/topics/agent-skill
