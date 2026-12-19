<script setup lang="ts">
import type { Fleet } from '@/api/mobile/fleet'
import { onLoad } from '@dcloudio/uni-app'
import { fetchOrderChoices } from '@/api/business/orders'
import { fleetDetail, saveFleet } from '@/api/mobile/fleet'

definePage({ name: 'fleet', style: { navigationBarTitleText: '车队详情', navigationBarBackgroundColor: '#2d7aff', navigationBarTextStyle: 'white' } })
const editing = ref(false)
const id = ref('')
const data = ref<Fleet>({})
const pending = ref(false)
const error = ref('')
const managers = ref<{ label: string, value: string }[]>([])
const toast = useGlobalToast()
const captainFields = [{ key: 'captainName', label: '车队长' }, { key: 'captainPhone', label: '车队长联系方式' }, { key: 'captainIdCard', label: '身份证号' }] as const
async function load() {
  pending.value = true
  error.value = ''
  try {
    if (id.value) {
      const row = await fleetDetail(id.value)
      if (!row || String(row.fleetId ?? row.teamId ?? row.id ?? id.value) !== id.value)
        throw new Error('车队信息不匹配')
      data.value = row
    }
    if (editing.value)
      managers.value = await fetchOrderChoices('employee', '').catch(() => [])
  }
  catch (e) {
    error.value = e instanceof Error ? e.message : '车队加载失败'
  }
  finally {
    pending.value = false
  }
}
onLoad((opts) => {
  id.value = String(opts?.id || '')
  editing.value = opts?.mode === 'edit' || opts?.mode === 'add'
  if (!id.value && opts?.mode !== 'add') {
    error.value = '缺少车队编号'
    return
  }
  uni.setNavigationBarTitle({ title: editing.value ? id.value ? '编辑车队' : '新建车队' : '车队详情' })
  void load()
})
function selectManager(index: number) {
  const manager = managers.value[index]
  if (manager) {
    data.value.managerId = manager.value
    data.value.managerName = manager.label
  }
}
async function save() {
  if (pending.value || !editing.value)
    return
  if (!data.value.fleetName?.trim())
    return toast.info('请输入车队名称')
  if (data.value.captainPhone && !/^1\d{10}$/.test(data.value.captainPhone))
    return toast.info('请输入正确的手机号')
  pending.value = true
  try {
    await saveFleet(id.value, data.value)
    toast.success('保存成功')
    uni.navigateBack()
  }
  catch (e) {
    toast.error(e instanceof Error ? e.message : '保存失败')
  }
  finally {
    pending.value = false
  }
}
</script>

<template>
  <view v-if="error" class="card" @click="load">
    {{ error }} · 重试
  </view>
  <view v-else-if="pending" class="card">
    处理中…
  </view>
  <view v-else class="wrap">
    <view class="card">
      <view class="title">
        基础信息
      </view>
      <view class="row">
        <text>{{ editing ? '* ' : '' }}车队名称</text><input v-model="data.fleetName" :disabled="!editing" :placeholder="editing ? '请输入车队名称' : '--'">
      </view>
      <view class="row">
        <text>负责人</text><picker :disabled="!editing || !managers.length" :range="managers" range-key="label" @change="selectManager(Number($event.detail.value))">
          {{ data.managerName || (editing ? managers.length ? '请选择负责人 ›' : '暂无可选负责人' : '--') }}
        </picker>
      </view>
      <view class="row">
        <text>速记码</text><input v-model="data.shorthandCode" :disabled="!editing" :placeholder="editing ? '请输入速记码' : '--'">
      </view>
      <view class="row">
        <text>备注</text><textarea v-model="data.remark" auto-height :maxlength="140" :disabled="!editing" :placeholder="editing ? '请输入备注' : '--'" />
      </view>
      <view v-if="editing" class="counter">
        {{ data.remark?.length || 0 }}/140
      </view>
    </view>
    <view class="card">
      <view class="title">
        车队长信息
      </view>
      <view v-for="field in captainFields" :key="field.key" class="row">
        <text>{{ field.label }}</text>
        <input v-if="editing" v-model="data[field.key]" :placeholder="`请输入${field.label}`">
        <text v-else>
          {{ field.key === 'captainIdCard' && data.captainIdCard ? `****${data.captainIdCard.slice(-4)}` : data[field.key] || '--' }}
        </text>
      </view>
    </view>
    <view v-if="!editing && data.bankList?.length" class="card">
      <view class="title">
        银行卡信息
      </view><view v-for="(bank, i) in data.bankList" :key="i" class="row">
        {{ bank.bankName }} {{ bank.accountNo ? `**** ${String(bank.accountNo).slice(-4)}` : '' }}
      </view>
    </view>
    <view v-if="editing" class="footer">
      <button type="primary" @click="save">
        保存
      </button>
    </view>
  </view>
</template>

<style scoped>
.wrap{padding-bottom:calc(88px + env(safe-area-inset-bottom))}
.card{background:white;border-radius:10px;margin:12px;padding:0 16px 10px;font-size:15px;color:#252933}
.title,.row{display:flex;align-items:center;min-height:52px}
.title{font-weight:700;font-size:17px}
.title:before{content:'';width:4px;height:16px;background:#2d7aff;margin-right:8px}
.row{justify-content:space-between;border-top:1px solid #f1f2f4;gap:10px}
.row input,.row textarea{flex:1;text-align:right;font-size:15px}
.counter{text-align:right;color:#999;font-size:12px}
.footer{background:white;position:fixed;bottom:0;left:0;right:0;padding:10px 16px calc(10px + env(safe-area-inset-bottom))}
.footer button{background:#2d7aff;font-size:16px;line-height:46px;border-radius:6px}
</style>
