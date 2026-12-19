<script setup lang="ts">
import { USE_MOCK } from '@/api/business/http'
import { loadPolicy } from '@/api/business/mine'

const props = defineProps<{ menu?: boolean, page?: boolean }>()
const current = ref<'privacy' | 'agreement'>('privacy')
const visible = ref(false)
const body = ref('')
const error = ref('')
let request = 0

async function open(key: 'privacy' | 'agreement') {
  const id = ++request
  current.value = key
  visible.value = true
  body.value = ''
  error.value = ''
  if (USE_MOCK)
    return
  try {
    const content = await loadPolicy(key)
    if (request === id)
      body.value = content
  }
  catch {
    if (request === id)
      error.value = '暂未获取到协议正文，点击重试'
  }
}
defineExpose({ open })
// doc 分支移动端原型的展示文本
const documents = {
  agreement: [
    '欢迎使用零壹TMS（以下简称"本平台"）。本协议是您与本平台之间关于使用运输管理服务所订立的协议。请您在使用前认真阅读，一旦使用即视为接受本协议全部条款。',
    '一、服务说明',
    '本平台为物流企业提供订单管理、运单调度、司机车辆与车队管理、在途跟踪、费用结算及业绩统计等一体化运输管理服务（TMS）。',
    '二、账号注册与安全',
    '1. 您应以真实、准确的企业及个人信息注册账号，并在信息变更时及时更新。',
    '2. 账号及密码由您妥善保管，因您保管不善造成的损失由您自行承担。',
    '3. 每个账号仅限授权范围内的员工在本企业业务中使用，不得转借、出租或转让。',
    '三、用户行为规范',
    '您承诺不利用本平台从事违法活动，不发布虚假货源或运单，不上传违法违规内容，不干扰平台正常运行或损害其他用户合法权益。',
    '四、费用与结算',
    '通过本平台发生的运费、油费、现金支出等费用，以实际业务单据及双方约定为准。您应对录入的费用数据真实性负责。',
    '五、知识产权',
    '本平台的软件、界面设计、商标及相关文档的知识产权归本平台所有，未经许可，您不得擅自使用、复制或传播。',
    '六、责任限制',
    '本平台按"现状"提供服务，对因不可抗力、网络故障、第三方原因等导致的服务中断或数据丢失，在法律允许的范围内不承担赔偿责任。',
    '七、协议变更与终止',
    '本平台有权根据业务调整适时修订本协议并予以公示。若您严重违反本协议，本平台有权暂停或终止向您提供服务。',
  ],
  privacy: [
    '零壹TMS（以下简称"本平台"）深知个人信息对您的重要性，将严格遵守法律法规，保护您的隐私权益。请您在使用本平台服务前，仔细阅读并充分理解本隐私协议。',
    '一、我们收集的信息',
    '1. 账号信息：您注册时提供的手机号码、企业名称、角色（管理员/调度/司机）等。',
    '2. 业务信息：为完成运输服务而录入的订单、运单、司机、车辆、挂车、车队及费用结算等信息。',
    '3. 位置信息：在运输在途环节，经您授权后采集的车辆定位轨迹，用于在途可视化与到发货提醒。',
    '4. 设备信息：为保障账号安全，记录的登录设备、IP 地址及操作日志。',
    '二、信息的使用',
    '我们仅在提供运输调度、运单管理、费用结算、业绩统计及安全保障等目的范围内使用您的信息，不会将上述信息用于与本服务无关的用途。',
    '三、信息的共享与披露',
    '未经您的同意，本平台不会向第三方共享您的个人信息，但以下情况除外：为完成运输业务而向相关承运方、货主披露必要信息；法律法规要求或司法机关依法提出的要求。',
    '四、信息存储与保护',
    '本平台采用加密传输、访问控制、操作审计等措施保护您的数据安全，信息存储于中华人民共和国境内，并在实现服务目的所必需的最短期限内保留。',
    '五、您的权利',
    '您有权查询、更正、删除您的个人信息，并有权撤回授权或注销账号。您可通过"我的-联系客服"行使上述权利。',
    '六、未成年人保护',
    '本平台主要面向企业用户提供运输管理服务，如无父母或监护人同意，未成年人请勿注册使用。',
    '七、协议更新',
    '本隐私协议可能适时更新，更新后我们将在平台内公布。若您继续使用本平台服务，即表示您接受更新后的协议。',
  ],
}
</script>

<template>
  <view v-if="!menu" class="links">
    <text @click="open('agreement')">
      《用户协议》
    </text>
    <text @click="open('privacy')">
      《隐私条款》
    </text>
  </view>
  <view v-if="page || visible" :class="{ overlay: !props.page }" @click.self="visible = false">
    <view class="paper">
      <text v-if="!page" class="close" @click="visible = false">
        ×
      </text>
      <view class="heading">
        {{ current === 'privacy' ? '隐私条款' : '用户协议' }}{{ USE_MOCK ? '（原型预览）' : '' }}
      </view>
      <scroll-view :key="current" scroll-y class="document">
        <template v-if="USE_MOCK">
          <view v-for="(line, i) in documents[current]" :key="i">
            {{ line }}
          </view>
        </template>
        <view v-else-if="error" @click="open(current)">
          {{ error }}
        </view>
        <view v-else class="body">
          {{ body || '正在加载…' }}
        </view>
      </scroll-view>
    </view>
  </view>
</template>

<style scoped>
.overlay {position:fixed;inset:0;z-index:1100;background:#0006;display:flex;align-items:flex-end}
.paper {position:relative;background:white;width:100%;color:#20242b}
.close {position:absolute;right:16px;top:12px;font-size:24px}
.paper .heading {text-align:center;font-size:18px}
.paper .document {height:calc(100vh - 110px)}
.overlay .document {height:65vh}

.body { white-space:pre-wrap; overflow-wrap:anywhere; }
.links { color:#1890ff; font-size:12px; text-align:center; }
.heading { padding:18px; font-weight:600; }
.document { height:65vh; font-size:14px; line-height:1.8; }
.document view { margin:0 20px 14px; }
</style>
