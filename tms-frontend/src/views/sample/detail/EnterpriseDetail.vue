<template>
  <div class="sample-controls">
    <label for="enterprise-demo-scenario">演示场景</label>
    <el-select id="enterprise-demo-scenario" v-model="scenario" :disabled="loading">
      <el-option label="正常加载" value="normal" />
      <el-option label="仅操作记录为空" value="no-logs" />
      <el-option label="查不到企业" value="empty" />
      <el-option label="首次加载失败" value="error" />
    </el-select>
  </div>

  <DetailPanel
    :loading="loading"
    :error="error"
    :empty="!enterprise"
    empty-text="暂无企业信息"
    @retry="loadEnterprise(true)"
  >
    <template v-if="enterprise">
      <DetailSection title="企业基本信息">
        <el-descriptions :column="2" border>
          <el-descriptions-item label="企业名称">{{ enterprise.name }}</el-descriptions-item>
          <el-descriptions-item label="统一社会信用代码">
            {{ enterprise.creditCode }}
          </el-descriptions-item>
          <el-descriptions-item label="联系人">{{ enterprise.contactName }}</el-descriptions-item>
          <el-descriptions-item label="联系电话">{{
            enterprise.contactPhone
          }}</el-descriptions-item>
          <el-descriptions-item label="注册地址" :span="2">
            <div class="registered-address">
              <span>{{ registeredAddressText }}</span>
              <el-button v-if="!addressDraft" link type="primary" @click="editAddress">
                编辑地址
              </el-button>
            </div>
          </el-descriptions-item>
        </el-descriptions>

        <el-form
          v-if="addressDraft"
          class="address-form"
          label-position="top"
          @submit.prevent="saveAddress"
        >
          <el-form-item label="省／市／区">
            <RegionCascader v-model="addressDraft.regionCodes" :options="demoRegionOptions" />
          </el-form-item>
          <el-form-item label="详细地址">
            <el-input v-model="addressDraft.detail" />
          </el-form-item>
          <el-button type="primary" native-type="submit" :disabled="!canSaveAddress">
            保存地址
          </el-button>
          <el-button @click="addressDraft = null">取消</el-button>
        </el-form>
      </DetailSection>

      <DetailSection title="操作记录">
        <OperationLog :records="enterprise.logs" />
      </DetailSection>
    </template>
  </DetailPanel>
</template>

<script setup lang="ts">
import { computed, ref, watch } from 'vue'
import DetailPanel from '@/components/detail/DetailPanel.vue'
import DetailSection from '@/components/detail/DetailSection.vue'
import OperationLog from '@/components/detail/OperationLog.vue'
import type { OperationLogRecord } from '@/components/detail/type'
import RegionCascader from '@/components/region/RegionCascader.vue'
import type { RegionCodePath } from '@/components/region/type'
import { demoRegionOptions } from './region-options'

const sampleEnterprise = {
  name: '某物流公司（演示）',
  creditCode: '91320115**********',
  contactName: '陈经理',
  contactPhone: '138****0018'
}

const sampleLogs: OperationLogRecord[] = [
  {
    operationtime: '2026-11-20 09:00:00',
    operationperson: '档案管理员',
    operation: '创建企业',
    remark: '录入企业基本信息及注册地址'
  },
  {
    operationtime: '2026-11-21 10:30:00',
    operationperson: '档案管理员',
    operation: '变更联系人',
    remark: '更新联系人为陈经理，并同步联系电话'
  }
]

type EnterpriseDetail = typeof sampleEnterprise & { logs: OperationLogRecord[] }
type DemoScenario = 'normal' | 'no-logs' | 'empty' | 'error'

const scenario = ref<DemoScenario>('normal')
const enterprise = ref<EnterpriseDetail | null>(null)
const loading = ref(false)
const error = ref('')

interface AddressDraft {
  regionCodes: RegionCodePath | null
  detail: string
}

const registeredAddress = ref<{ regionCodes: RegionCodePath; detail: string }>({
  regionCodes: ['320000', '320100', '320115'],
  detail: '某物流园办公楼'
})
const addressDraft = ref<AddressDraft | null>(null)
const canSaveAddress = computed(() =>
  Boolean(addressDraft.value?.regionCodes && addressDraft.value.detail.trim())
)

const registeredAddressText = computed(() => {
  const { regionCodes, detail } = registeredAddress.value
  const [provinceCode, cityCode, districtCode] = regionCodes
  const province = demoRegionOptions.find((region) => region.value === provinceCode)
  const city = province?.children?.find((region) => region.value === cityCode)
  const district = city?.children?.find((region) => region.value === districtCode)
  return [province?.label, city?.label, district?.label, detail].join('')
})

function editAddress() {
  addressDraft.value = {
    regionCodes: [...registeredAddress.value.regionCodes],
    detail: registeredAddress.value.detail
  }
}

function saveAddress() {
  const draft = addressDraft.value
  if (!draft?.regionCodes || !draft.detail.trim()) return

  registeredAddress.value = { regionCodes: draft.regionCodes, detail: draft.detail.trim() }
  addressDraft.value = null
}

async function loadEnterprise(isRetry = false) {
  if (loading.value) return

  const selectedScenario = scenario.value
  loading.value = true
  error.value = ''
  enterprise.value = null
  addressDraft.value = null

  // 模拟接口延迟，方便切换并观察页面状态。
  await new Promise<void>((resolve) => setTimeout(resolve, 500))

  if (selectedScenario === 'error' && !isRetry) {
    error.value = '暂时无法获取企业信息，请重试。'
  } else if (selectedScenario !== 'empty') {
    enterprise.value = {
      ...sampleEnterprise,
      logs: selectedScenario === 'no-logs' ? [] : sampleLogs
    }
  }

  loading.value = false
}

watch(scenario, () => void loadEnterprise(), { immediate: true })
</script>

<style scoped>
.sample-controls {
  display: grid;
  gap: 6px;
  max-width: 220px;
  margin-bottom: 16px;
}

.registered-address {
  display: flex;
  flex-wrap: wrap;
  align-items: center;
  gap: 4px 12px;
  overflow-wrap: anywhere;
}

.address-form {
  max-width: 460px;
  margin-top: 16px;
}
</style>
