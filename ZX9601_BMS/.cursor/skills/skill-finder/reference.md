# Skill Finder — 参考资源

## 技能目录 / 榜单

| 名称 | URL | 说明 |
|------|-----|------|
| skills.sh | https://skills.sh | 最大的开源 Skill 索引，含安装量和排行榜 |
| AgentDepot | https://agentdepot.dev | 可视化浏览 agent/skill/rules |
| SkillsMP | https://skillsmp.com | GitHub 技能项目索引，支持分类搜索 |

## 精选仓库

| 仓库 | 星标 | 特点 |
|------|------|------|
| [heilcheng/awesome-agent-skills](https://github.com/heilcheng/awesome-agent-skills) | 4.1k | 最全的跨 Agent 技能索引，含 156+ 技能 |
| [sickn33/antigravity-awesome-skills](https://github.com/sickn33/antigravity-awesome-skills) | 34k | 1400+ 技能，支持 Claude/Cursor/Codex |
| [spencerpauly/awesome-cursor-skills](https://github.com/spencerpauly/awesome-cursor-skills) | 150 | 专注 Cursor 的精选技能列表 |
| [AbsolutelySkilled/AbsolutelySkilled](https://github.com/AbsolutelySkilled/AbsolutelySkilled) | 128 | 全球开发者贡献的技能集合 |
| [vercel-labs/skills](https://github.com/vercel-labs/skills) | — | `npx skills` CLI 官方仓库，含 Vercel 专属技能 |

## GitHub Topics 导航

- https://github.com/topics/cursor-skills
- https://github.com/topics/cursor-agents
- https://github.com/topics/agent-skill

## Cursor 官方

- 官方文档：https://cursor.com/docs/skills
- Marketplace：https://cursor.com/marketplace（含 MCP/Plugin 捆绑的技能）

## 按领域推荐

### 嵌入式 / C 固件（适配你的 BMS 项目）
目前社区暂无专门的嵌入式 Skill 包，**最佳方案是自建**。可参考的通用技能：

| 技能 | 仓库 | 用途 |
|------|------|------|
| systematic-debugging | sickn33/antigravity | 系统化调试方法论 |
| sentry-code-simplifier | sickn33/antigravity | C/C++ 代码简化与安全扫描 |

建议为 BMS 项目创建专属技能，包含：
- HAL/LL 库函数说明
- Flash 读写协议细节
- RTC 时间管理逻辑
- 固件编码规范（MISRA-C 子集）

### 代码质量
| 技能 | 仓库 | 用途 |
|------|------|------|
| code-review | sickn33/antigravity | PR/代码评审 |
| testing | sickn33/antigravity | 自动化测试 |
| static-analysis | sickn33/antigravity | 静态分析 |

### 文档
| 技能 | 仓库 | 用途 |
|------|------|------|
| readme | sickn33/antigravity | README 生成 |
| docx | sickn33/antigravity | Word 文档创建 |
| pdf | sickn33/antigravity | PDF 处理 |
| markdown | sickn33/antigravity | Markdown 优化 |

### 前端 / UI
| 技能 | 仓库 | 用途 |
|------|------|------|
| frontend-design | skillssh/skills | 前端设计最佳实践 |
| tailwind | sickn33/antigravity | Tailwind CSS |
| shadcn | sickn33/antigravity | shadcn/ui 组件库 |
| playwright | sickn33/antigravity | E2E 测试 |

### 云 / DevOps
| 技能 | 仓库 | 用途 |
|------|------|------|
| vercel-* | microsoft/... | Vercel 部署优化 |
| azure-* | microsoft/azure-skills | Azure 全套服务（220万安装量） |
| github-actions | larksuite/cli | GitHub Actions 文档 |
| k8s | sickn33/antigravity | Kubernetes |

### 数据库
| 技能 | 仓库 | 用途 |
|------|------|------|
| supabase | get-convex/agent-skills | Supabase |
| postgres | skillssh/skills | PostgreSQL 最佳实践 |
| sqlite | sickn33/antigravity | SQLite |

### 数据处理 / 文件
| 技能 | 仓库 | 用途 |
|------|------|------|
| excel | sickn33/antigravity | Excel/CSV 处理 |
| xlsx | sickn33/antigravity | XLSX 文件 |
| extract | sickn33/antigravity | 数据提取 |
| algorithmic-art | sickn33/antigravity | 数据可视化 |
