# 详情区块通用组件

运单详情 / 审批详情由若干区块拼装，这里放**不含业务字段**的通用原语。

数据都来自 `src/api/business`（后端 DTO 经 `adapters.ts` 映射成视图模型），
区块本身不发请求，也不认后端字段名（`order_No`、`current_task_name` 之类只在 adapters 里出现）。

| 组件 | 文件 | 作用 |
| --- | --- | --- |
| `<DetailSection>` | `detail/section.vue` | 区块外壳：左侧竖条标题、右侧插槽、折叠、底部插槽 |
| `<DetailFieldList>` | `detail/field-list.vue` | 「标签-值」列表，支持 1 列 / 2 列网格、跨列、复制 |
| `<DetailPhotoGroup>` | `detail/photo-group.vue` | 图片组：`list` 竖排大图（凭证默认）/ `grid` 九宫格 |
| `<DetailTimeline>` | `detail/timeline.vue` | 审批流程时间轴 |
| `<DetailStatusBadge>` | `detail/status-badge.vue` | 状态徽章：`bordered`（详情）/ `plain`（列表） |

## DetailSection

| 参数 | 类型 | 默认值 | 说明 |
| --- | --- | --- | --- |
| title | string | '' | 区块标题（左侧蓝竖条与参考项目一致） |
| collapsible | boolean | false | 是否可折叠 |
| defaultExpanded | boolean | true | 折叠时默认展开 |
| showMore | boolean | false | 是否显示「查看更多」 |
| moreText | string | '查看更多' | 查看更多文案 |
| transparent | boolean | false | 透明背景（嵌在卡片内时用） |
| customClass | string | '' | 根节点附加类名 |

事件：`toggle(expanded)`、`more`。
插槽：`default`、`right`（状态标签/「编辑」按钮）、`footer`。

## DetailFieldList

| 参数 | 类型 | 默认值 | 说明 |
| --- | --- | --- | --- |
| fields | DetailField[] | [] | `{ label, value, span?, copyable?, prefix? }` |
| columns | 1 \| 2 | 1 | 1=单列行（运单详情，原型 `.f-row`）；2=两列网格（审批 / 在途费用详情） |
| labelWidth | string | '86px' | 单列模式下标签宽度 |

事件：`copy(field)`，点击复制图标写入剪贴板；空值统一渲染 `--`。

## DetailPhotoGroup

| 参数 | 类型 | 默认值 | 说明 |
| --- | --- | --- | --- |
| files | `FileVO[] \| string[] \| string` | [] | 兼容后端三种附件口径，内部用 `adapters.toFileList` 归一 |
| layout | 'list' \| 'grid' | 'list' | list=竖排大图（凭证样式），grid=小方块 |
| max | number | 9 | 最多展示几张，超出显示 +N |
| emptyText | string | '暂无图片' | 空态文案 |

点击缩略图调用 `uni.previewImage`。

## DetailTimeline

| 参数 | 类型 | 默认值 | 说明 |
| --- | --- | --- | --- |
| tasks | FlowTask[] | [] | 流程任务（taskName / handlerNames / auditStatus / auditRemark / finishTime / commentList） |
| emptyText | string | '暂无审批记录' | 空态文案 |

- 未处理节点圆点为灰色，已处理按状态着色（通过绿、驳回红、撤销灰、其它蓝）。
- 审核节点显示审批状态标签，发起/抄送节点显示节点类型。

## 说明

- 原语不发请求，数据全部由 props 传入，便于在 `pages/dev-preview` 单独验收。
- 业务区块（`<WaybillBaseInfo>` 等）在其上拼装，见 `components/waybill/README.md`。
- 后端字段 → 视图模型的转换只在 `src/api/business/adapters.ts`，区块里不应出现后端命名
  （评审结论：显式 DTO 映射、只读，不在组件里改名回传）。
