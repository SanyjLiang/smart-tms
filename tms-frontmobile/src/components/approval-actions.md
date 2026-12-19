## ApprovalActions

审批操作区（严格对齐原型 `approval-list.html` 的审核弹窗）。

- 弹窗：居中卡片（宽 84%、最大 400、圆角 14）+ **审核结果必填单选**（审核通过 / 审核驳回）
  + 备注（0/140）+ 底部「取消 / 确认」
- 只有「待审核/审核中」的单据才出现「审核」按钮；`canAudit=false` 时不渲染触发按钮
- 单据发起人且流程流转中时，额外提供「撤销」

### 基础用法

```vue
<!-- 列表页：卡片上的「审核」按钮弹窗（显隐由页面控制） -->
<approval-actions
  mode="dialog"
  v-model:visible="auditVisible"
  :loading="auditLoading"
  @audit="onAudit"
/>

<!-- 详情页：底部固定条 -->
<approval-actions
  :status="detail.auditStatus"
  :can-audit="detail.canAudit"
  :can-cancel="detail.canCancel"
  :loading="submitting"
  @audit="onAudit"
  @cancel="onCancel"
/>
```

### Props

| 参数 | 类型 | 默认值 | 说明 |
| --- | --- | --- | --- |
| status | FlowAuditStatus | — | 1待审核 2审核中 3审核通过 4审核驳回 5已抄送 9审核撤销 |
| canAudit | boolean | false | 当前登录人是否可审核 |
| canCancel | boolean | false | 当前登录人是否可撤销 |
| loading | boolean | false | 提交中 |
| mode | 'bar' \| 'inline' \| 'dialog' | 'bar' | bar=底部固定条；inline=区块内按钮；dialog=只渲染弹窗 |
| visible | boolean | false | 弹窗显隐（`mode="dialog"` 用 `v-model:visible`） |
| disabled | boolean | false | 禁用 |
| maxlength | number | 140 | 备注字数上限（原型 0/140） |
| readonlyLabel | string | '审批状态' | bar/inline 无可执行动作时的前缀文案 |
| customClass | string | '' | 根节点附加类名 |

### Events

| 名称 | 说明 |
| --- | --- |
| audit | `{ auditStatus: 3 \| 4, auditRemark: string }` |
| cancel | 撤销流程 |
| update:visible | 弹窗显隐变化（`mode="dialog"`） |

### Slots

| 名称 | 说明 |
| --- | --- |
| extra | 状态行/底部条左侧附加信息（如单号 + 金额） |

### 说明

- 未选审核结果点「确认」会拦截并 toast「请选择审核结果」；备注上限 140 字（原型 0/140）。
- 接口调用由页面负责（`submitFlowAudit()`）；**后端当前没有审核提交接口**（评审 P0-1），
  该函数会抛 `ApiPendingError`，页面 catch 后把原因 toast 出来。
- 无可执行动作时展示「审批状态 + 状态标签」，不会把整块藏掉。
- `mode="bar"` 内部复用 `<FormActionBar>`（主按钮=审核，次要按钮=撤销）。
