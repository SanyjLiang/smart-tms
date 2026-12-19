# 公共详情组件

管理端的运单详情、企业详情等页面可以共用这一套组件。页面负责请求接口和转换数据，组件负责展示整页状态、信息区块、操作记录和装卸凭证。

| 组件 | 用途 |
| --- | --- |
| [DetailPanel](./DetailPanel.vue) | 显示整页的加载、失败、空数据或正常内容 |
| [DetailSection](./DetailSection.vue) | 提供带标题的区块，内部可放字段、表格或其他组件 |
| [OperationLog](./OperationLog.vue) | 按操作时间倒序展示日志 |
| [WaybillVouchers](./WaybillVouchers.vue) | 按装货和卸货分组展示凭证，并预览图片 |

## 快速接入

下面的企业详情示例使用模拟接口。接入业务时，将 `fetchEnterprise` 替换为实际的详情请求。

```vue
<template>
  <DetailPanel
    :loading="loading"
    :error="error"
    :empty="!enterprise"
    empty-text="暂无企业信息"
    @retry="loadEnterprise"
  >
    <template v-if="enterprise">
      <DetailSection title="企业基本信息">
        <el-descriptions :column="1" border>
          <el-descriptions-item label="企业名称">{{ enterprise.name }}</el-descriptions-item>
        </el-descriptions>
      </DetailSection>

      <DetailSection title="操作记录">
        <OperationLog :records="enterprise.logs" />
      </DetailSection>
    </template>
  </DetailPanel>
</template>

<script setup lang="ts">
import { onMounted, ref } from 'vue'
import DetailPanel from '@/components/detail/DetailPanel.vue'
import DetailSection from '@/components/detail/DetailSection.vue'
import OperationLog from '@/components/detail/OperationLog.vue'
import type { OperationLogRecord } from '@/components/detail/type'

interface Enterprise {
  name: string
  logs: OperationLogRecord[]
}

const enterprise = ref<Enterprise | null>(null)
const loading = ref(false)
const error = ref('')

function fetchEnterprise(): Promise<Enterprise | null> {
  return Promise.resolve({ name: '某物流公司（演示）', logs: [] })
}

async function loadEnterprise() {
  if (loading.value) return

  loading.value = true
  error.value = ''
  try {
    enterprise.value = await fetchEnterprise()
  } catch {
    error.value = '暂时无法获取企业信息，请重试。'
  } finally {
    loading.value = false
  }
}

onMounted(loadEnterprise)
</script>
```

## 组件参数

### `DetailPanel`

| 参数 | 类型 | 说明 |
| --- | --- | --- |
| `loading` | `boolean` | 加载中，默认为 `false` |
| `error` | `string` | 错误文案，非空时显示错误和「重试」按钮 |
| `empty` | `boolean` | 整条详情不存在，默认为 `false` |
| `emptyText` | `string` | 整页空态文案，默认为「暂无详情」 |

状态按**加载 → 失败 → 空数据 → 默认插槽**的顺序判定。点击「重试」会发出无参数的 `retry` 事件，由页面监听并重新请求。`empty` 根据整条详情是否存在来设置，例如 `:empty="!enterprise"`。日志为空时，企业信息仍然显示，由日志组件处理自己的空态。

### `DetailSection`

必传 `title: string`。写在 `<DetailSection>` 内的内容会渲染到默认插槽。可以重复使用同一个组件，分别展示基本信息、费用、地址或日志。

### `OperationLog`

`records` 接收 `readonly OperationLogRecord[]`，省略或传空数组时显示「暂无操作记录」。日志按 `operationtime` 倒序展示，原数组顺序不变。长备注可悬浮查看。

```ts
import type { OperationLogRecord } from '@/components/detail/type'

const records: OperationLogRecord[] = [
  {
    operationtime: '2026-11-21 10:30:00',
    operationperson: '档案管理员',
    operation: '变更联系人',
    remark: '更新联系人及联系电话'
  }
]
```

时间需先统一转换为北京时间、补齐为 `YYYY-MM-DD HH:mm:ss`，以保证排序正确。接口返回的空备注可在页面转换为 `—`。

### `WaybillVouchers`

`loadingVoucher` 和 `unloadingVoucher` 分别接收装货、卸货记录，类型均为 `WaybillVoucher | null`，可省略。无记录时，各组分别显示「暂无装货凭证」或「暂无卸货凭证」。已有提交记录但 `images` 为空时，该组显示「暂无附件」。点击缩略图可预览同组图片。

```vue
<template>
  <DetailSection title="装卸凭证">
    <WaybillVouchers :loading-voucher="loadingVoucher" :unloading-voucher="null" />
  </DetailSection>
</template>

<script setup lang="ts">
import DetailSection from '@/components/detail/DetailSection.vue'
import WaybillVouchers from '@/components/detail/WaybillVouchers.vue'
import type { WaybillVoucher } from '@/components/detail/type'
import loadingImage from '@/views/sample/detail/assets/loading-voucher.png'

const loadingVoucher: WaybillVoucher = {
  submitter: '张师傅',
  submittedAt: '2026-11-20 09:55:00',
  images: [{ name: '装货确认单', url: loadingImage }]
}
</script>
```

对接真实接口时，由页面将附件转换为 `{ name, url }`，其中 `url` 应为当前浏览器可加载的图片地址。上传、审核以及非图片附件的处理由对应业务功能提供。

## 示例入口

启动管理端开发服务后，可从示例侧栏打开以下页面。两页都提供「演示场景」选择器。

| 路由 | 验证内容 |
| --- | --- |
| `/sample/detail` | 运单详情、操作日志、装卸凭证及图片预览。切换「装卸凭证均已提交」可查看签收回单。见[运单详情示例](../../views/sample/detail/index.vue) |
| `/sample/enterprise-detail` | 基本信息、日志空态、整页空态和失败重试。见[企业详情示例](../../views/sample/detail/EnterpriseDetail.vue) |

共享类型统一从 [type.ts](./type.ts) 导入。`WaybillAddress` 供运单页展示装卸地址使用，经纬度约定为 GCJ-02，缺失时传 `null`。
