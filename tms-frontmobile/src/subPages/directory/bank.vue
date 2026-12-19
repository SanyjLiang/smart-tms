<script setup lang="ts">
import type { FileVO } from '@/api/business/types'
import type { BankCard } from '@/api/mobile/bank'
import { onLoad } from '@dcloudio/uni-app'
import { UPLOAD_FOLDER } from '@/api/business/upload'
import { bankDetail, saveBank } from '@/api/mobile/bank'

definePage({ name: 'bank-edit', style: { navigationBarTitleText: '添加银行卡', navigationBarBackgroundColor: '#2d7aff', navigationBarTextStyle: 'white' } })
const banks = ['工商银行', '农业银行', '中国银行', '建设银行', '交通银行', '兴业银行', '招商银行', '浦发银行', '民生银行', '邮政储蓄银行']
const card = ref<BankCard>({})
const photos = ref<FileVO[]>([])
const uploads = ref({ uploading: 0, failed: 0 })
const pending = ref(false)
const error = ref('')
const toast = useGlobalToast()
const id = ref('')
async function load() {
  pending.value = true
  error.value = ''
  try {
    const row = await bankDetail(id.value)
    card.value = row
    photos.value = row.cardFrontImg ? [{ fileKey: row.cardFrontImg }] : []
  }
  catch (e) {
    error.value = e instanceof Error ? e.message : '银行卡加载失败'
  }
  finally {
    pending.value = false
  }
}
onLoad((opts) => {
  if (opts?.id) {
    id.value = String(opts.id)
    uni.setNavigationBarTitle({ title: '编辑银行卡' })
    void load()
  }
})
async function save() {
  if (pending.value || error.value || uploads.value.uploading || uploads.value.failed)
    return
  const data = card.value
  if (!data.bankName || !data.accountName?.trim() || !data.branchName?.trim())
    return toast.info('请填写完整银行卡信息')
  if (!/^\d{12,23}$/.test(data.bankAccount?.trim() || ''))
    return toast.info('请检查银行账号')
  pending.value = true
  try {
    await saveBank({ ...data, cardFrontImg: photos.value[0]?.fileKey || '' })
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
  <view v-if="error" class="panel" @click="load">
    {{ error }} · 重试
  </view>
  <view v-else-if="pending && !card.bankCardId && id" class="panel">
    正在加载…
  </view>
  <view v-else class="wrap">
    <view class="panel">
      <view class="title">
        银行卡信息
      </view>
      <view class="row">
        <text>银行类型</text><picker :range="banks" :value="banks.indexOf(card.bankName || '')" @change="card.bankName = banks[Number($event.detail.value)]">
          {{ card.bankName || '请选择银行类型' }} ›
        </picker>
      </view>
      <view class="row">
        <text>开户名</text><input v-model="card.accountName" placeholder="请输入开户名">
      </view>
      <view class="row">
        <text>银行账号</text><input v-model="card.bankAccount" type="text" :maxlength="23" placeholder="请输入银行账号">
      </view>
      <view class="row">
        <text>支行名称</text><input v-model="card.branchName" placeholder="请输入支行名称">
      </view>
      <voucher-upload v-model="photos" label="银行卡正面" :folder-type="UPLOAD_FOLDER.BANK" :max="1" :disabled="pending" @state-change="uploads = $event" />
    </view>
    <view class="save">
      <button type="primary" :loading="pending" :disabled="pending || !!uploads.uploading || !!uploads.failed" @click="save">
        保存
      </button>
    </view>
  </view>
</template>

<style scoped>
.wrap{padding-bottom:calc(96px + env(safe-area-inset-bottom))}
.panel{margin:12px;background:white;border-radius:10px;padding:12px 16px;color:#222;font-size:15px}
.title{font-size:17px;font-weight:700;line-height:38px}
.row{display:flex;align-items:center;justify-content:space-between;min-height:52px;border-top:1px solid #eee}
.row text:before{content:'*';color:#f5222d;margin-right:4px}
.row input{flex:1;text-align:right;font-size:15px}
.save{position:fixed;bottom:0;left:0;right:0;background:white;padding:10px 16px calc(10px + env(safe-area-inset-bottom))}
.save button{background:#2d7aff;line-height:46px;font-size:16px;border-radius:6px}
</style>
