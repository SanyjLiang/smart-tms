<script setup lang="ts">
import { onLoad } from '@dcloudio/uni-app'

definePage({ name: 'service', style: { navigationBarTitleText: '在线客服', navigationBarBackgroundColor: '#2d7aff', navigationBarTextStyle: 'white' } })
const { isDriver } = useRole()
const assistant = ref(false)
const agents = computed(() => isDriver.value ? ['通用智能体', '知识库助手'] : ['通用智能体', '知识库助手', '运务智能体'])
const active = ref(0)
const input = ref('')
const history = ref<string[]>([])
const questions = computed(() => !assistant.value
  ? ['如何新建运单？', '费用如何结算？', '车辆定位不准', '账号登录问题']
  : [
      ['如何使用零壹TMS？', '如何上报费用？'],
      ['什么是截单？', '什么是应付结算？', '什么是铅封？'],
      ['如何分配订单？', '如何审批费用？'],
    ][active.value])
onLoad((opts) => {
  assistant.value = opts?.mode === 'assistant'
  if (assistant.value)
    uni.setNavigationBarTitle({ title: '智能助手' })
})
function reset(index: number) {
  active.value = index
  input.value = ''
  history.value = []
}
function answer(q: string) {
  if (/定位/.test(q))
    return '请检查定位权限和网络连接，在开阔处重新获取位置。'
  if (/账号|登录/.test(q))
    return '请确认企业全称和登录身份。平台员工使用账号与图形验证码，司机使用手机号与短信验证码。'
  if (/铅封/.test(q))
    return '铅封用于运输交接核验，可在运单详情查看铅封号。'
  if (/截单/.test(q))
    return '截单后不能再新增或修改装卸货记录。'
  if (/结算/.test(q))
    return '运输完成后，平台在运单列表选择应付结算，核对收款信息和费用后提交。'
  if (/审批|审核/.test(q))
    return '平台员工可在首页进入待我审批，核对单据和凭证后选择通过或驳回。'
  if (/费用|上报/.test(q))
    return '司机从首页进入费用上报，选择运单和费用类型，填写金额、上传凭证后提交。'
  if (/订单|运单|分配/.test(q))
    return '平台员工在订单列表发布订单，再通过分配选择司机和车辆。司机在运单页查看任务。'
  if (/如何使用/.test(q))
    return isDriver.value ? '从运单页查看任务，运输中可上传装卸货凭证并上报费用。' : '首页可进入订单、运单、费用列表和待我审批。'
  return '暂未找到匹配的操作说明，请换个关键词或通过“我的 → 意见反馈”提交问题。'
}
function send(q: string) {
  if (!q.trim())
    return
  history.value.push(q.trim(), answer(q))
  input.value = ''
}
</script>

<template>
  <view class="chat">
    <view v-if="assistant" class="tabs">
      <text v-for="(agent, i) in agents" :key="agent" :class="{ active: i === active }" @click="reset(i)">
        {{ agent }}
      </text><text @click="reset(active)">
        清空
      </text>
    </view>
    <scroll-view class="log" scroll-y :scroll-into-view="`line${history.length}`">
      <view class="time">
        {{ assistant ? '本地操作指南 · 不查询业务数据' : '—— 客服工作时间 9:00-18:00 ——' }}
      </view>
      <view class="name">
        {{ assistant ? agents[active] : '零壹TMS客服 · 自动回复' }}
      </view>
      <view class="bubble">
        {{ assistant ? '请选择或输入你的问题' : '您好，欢迎咨询零壹TMS，请问有什么可以帮您？' }}
      </view>
      <view v-for="q in questions" :key="q" class="question" @click="send(q)">
        {{ q }}
      </view>
      <view v-for="(line, i) in history" :id="`line${i + 1}`" :key="i" class="bubble" :class="{ own: i % 2 === 0 }">
        {{ line }}
      </view>
    </scroll-view>
    <view class="send">
      <input v-model="input" maxlength="300" confirm-type="send" placeholder="请输入您的问题" @confirm="send(input)"><text @click="send(input)">
        发送
      </text>
    </view>
  </view>
</template>

<style scoped>
.chat{height:calc(100vh - var(--window-top,0px));display:flex;flex-direction:column;background:#f5f6f8;font-size:14px;color:#252933}
.log{flex:1;height:0}
.tabs,.send{display:flex;justify-content:space-between;background:white;padding:14px;align-items:center}
.active,.question{color:#2d7aff}
.time,.name{color:#89909c;font-size:12px;margin:16px}
.time{text-align:center}
.bubble,.question{margin:10px 16px;background:white;border-radius:10px;padding:12px;line-height:1.6;max-width:75%;width:fit-content;overflow-wrap:anywhere}
.own,.send text{background:#2d7aff;color:white;margin-left:auto}
.send{padding-bottom:calc(12px + env(safe-area-inset-bottom))}
.send input{flex:1;background:#f5f6f8;border-radius:6px;padding:10px}
.send text{padding:10px 18px;border-radius:6px;margin-left:10px}
</style>
