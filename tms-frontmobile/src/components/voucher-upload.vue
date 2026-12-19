<script lang="ts" setup>
import type { FileVO } from '@/api/business/types'
import { computed, ref, watch } from 'vue'
import { USE_MOCK } from '@/api/business/http'
import {
  buildUploadFormData,
  buildUploadHeader,
  fileUrl,
  resolveUploadFile,
  UPLOAD_FOLDER,
  uploadAction,
} from '@/api/business/upload'
import { useGlobalToast } from '@/composables/useGlobalToast'

/**
 * 凭证图片上传（对齐原型 waybill-loadunload-edit.html + c5 文件接口）。
 *
 * 关键行为：
 * - 每张图独立状态 `uploading / success / failed`，失败瓦片留在网格里可重试；
 * - 并发 2，单文件自动重试 2 次（500ms / 1500ms 退避），仍失败才置 failed；
 * - v-model 只暴露**已成功**的 FileVO[]，上传中/失败不污染提交数据；
 * - 删除上传中的瓦片会 abort 请求；切换运单/类型时父组件重置 v-model，网格同步清空；
 * - 上传中允许继续选图（进队列），提交按钮由父页面按 `state-change` 禁用。
 *
 * c5 上传只返回 fileKey，展示走 `/common/file/url`（见 api/business/upload.ts）。
 */
interface Props {
  modelValue: FileVO[]
  /** 组标题，如「凭证」「人车合影」 */
  label?: string
  required?: boolean
  max?: number
  /** 只读：不显示添加块与删除角标 */
  readOnly?: boolean
  /** 提交中/截单：整体禁用添加入口 */
  disabled?: boolean
  /** 隐藏表头（标题 + 数量）与外层卡片留白，用于嵌进表单行 */
  hideHead?: boolean
  tip?: string
  customClass?: string
  /**
   * 形态：
   * - `default`：表头「标题 + 成功/上限计数」，一块白卡（费用上报、意见反馈沿用）；
   * - `card`：原型 `.up-card`，表头带下边框、网格独立内边距、`*` 在标题前、不显示计数。
   */
  variant?: 'default' | 'card'
  /** 上传目录（c5 `folder` 1~20，内部按业务名映射） */
  folderType?: string
  /** 兼容旧用法：等价于 folderType */
  scene?: string
}

interface UploadItem {
  uid: string
  localPath: string
  name: string
  status: 'uploading' | 'success' | 'failed'
  progress: number
  fileKey?: string
  fileUrl?: string
  error?: string
  retryCount: number
  task?: any
}

const props = withDefaults(defineProps<Props>(), {
  label: '',
  required: false,
  max: 6,
  readOnly: false,
  disabled: false,
  hideHead: false,
  tip: '',
  customClass: '',
  variant: 'default',
  folderType: UPLOAD_FOLDER.WAYBILL,
  scene: '',
})

const emit = defineEmits<{
  (e: 'update:modelValue', files: FileVO[]): void
  (e: 'change', files: FileVO[]): void
  (e: 'state-change', state: { uploading: number, failed: number, success: number, total: number }): void
}>()

const toast = useGlobalToast()

let uidSeed = 0
const items = ref<UploadItem[]>([])
const uploadFolder = computed(() => props.scene || props.folderType)

/** 父组件替换 v-model（加载记录 / 清空表单）时，同步整组瓦片 */
let emitting = false
watch(() => props.modelValue, (files) => {
  if (emitting)
    return
  const next = files ?? []
  const currentKeys = items.value.filter(item => item.status === 'success').map(item => item.fileKey)
  const same = next.length === currentKeys.length && next.every((file, index) => file.fileKey === currentKeys[index])
  if (same)
    return
  // 外部数据源变了（切换类型/运单）：在途任务全部作废，避免旧图回写新表单
  for (const item of items.value) {
    if (item.status === 'uploading')
      item.task?.abort?.()
  }
  items.value = next.map(file => ({
    uid: `s${++uidSeed}`,
    localPath: fileUrl(file),
    name: file.fileName || file.fileKey.split('/').pop() || 'image',
    status: 'success' as const,
    progress: 100,
    fileKey: file.fileKey,
    fileUrl: file.fileUrl,
    retryCount: 0,
  }))
  notify()
}, { deep: true, immediate: true })

const successCount = computed(() => items.value.filter(item => item.status === 'success').length)
const uploadingCount = computed(() => items.value.filter(item => item.status === 'uploading').length)
const failedCount = computed(() => items.value.filter(item => item.status === 'failed').length)
const canAdd = computed(() => !props.readOnly && !props.disabled && items.value.length < props.max)

function notify() {
  emit('state-change', {
    uploading: uploadingCount.value,
    failed: failedCount.value,
    success: successCount.value,
    total: items.value.length,
  })
}

function syncModel() {
  const files: FileVO[] = items.value
    .filter(item => item.status === 'success' && item.fileKey)
    .map(item => ({
      fileKey: item.fileKey as string,
      fileName: item.name,
      fileUrl: item.fileUrl,
    }))
  emitting = true
  emit('update:modelValue', files)
  emit('change', files)
  emitting = false
  emit('state-change', {
    uploading: uploadingCount.value,
    failed: failedCount.value,
    success: successCount.value,
    total: items.value.length,
  })
}

function choose() {
  if (!canAdd.value)
    return
  const count = props.max - items.value.length
  if (count <= 0)
    return
  uni.chooseImage({
    count,
    sizeType: ['compressed'],
    sourceType: ['album', 'camera'],
    success: (res) => {
      const paths = (res.tempFilePaths as string[]) ?? []
      for (const path of paths) {
        const item: UploadItem = {
          uid: `u${++uidSeed}`,
          localPath: path,
          name: path.split('/').pop() || `image-${uidSeed}.jpg`,
          status: 'uploading',
          progress: 0,
          retryCount: 0,
        }
        items.value.push(item)
        // 必须拿回数组里的响应式代理再入队，否则 progress/status 的变更不会触发视图更新
        const stored = items.value[items.value.length - 1]
        enqueue(stored)
      }
      notify()
    },
  })
}

/** 上传队列：并发 2，失败自动重试 2 次 */
let queue: UploadItem[] = []
let running = 0
const CONCURRENCY = 2
const MAX_RETRY = 2

function enqueue(item: UploadItem) {
  queue.push(item)
  pump()
}

function pump() {
  while (running < CONCURRENCY && queue.length) {
    const item = queue.shift()
    if (!item || item.status !== 'uploading')
      continue
    running++
    void runOne(item).finally(() => {
      running--
      pump()
    })
  }
}

async function runOne(item: UploadItem) {
  item.status = 'uploading'
  item.error = ''
  item.progress = 0
  notify()
  try {
    const file = await uploadWithRetry(item)
    item.status = 'success'
    item.fileKey = file.fileKey
    item.fileUrl = file.fileUrl
    item.progress = 100
    syncModel()
  }
  catch (err) {
    item.status = 'failed'
    item.error = err instanceof Error ? err.message : '上传失败'
    notify()
  }
}

async function uploadWithRetry(item: UploadItem): Promise<FileVO> {
  let attempt = 0
  while (true) {
    try {
      return await uploadOnce(item)
    }
    catch (err) {
      attempt++
      item.retryCount = attempt
      if (attempt > MAX_RETRY)
        throw err
      await delay(attempt === 1 ? 500 : 1500)
    }
  }
}

function delay(ms: number) {
  return new Promise(resolve => setTimeout(resolve, ms))
}

function readMockFailFlag(): boolean {
  try {
    const storage = (globalThis as any).localStorage
    const left = Number(storage?.getItem('tms:mock-upload-fail') || 0)
    if (!Number.isFinite(left) || left <= 0)
      return false
    if (left <= 1)
      storage.removeItem('tms:mock-upload-fail')
    else
      storage.setItem('tms:mock-upload-fail', String(left - 1))
    return true
  }
  catch {
    return false
  }
}

function uploadOnce(item: UploadItem): Promise<FileVO> {
  if (USE_MOCK) {
    return new Promise((resolve, reject) => {
      item.progress = 30
      notify()
      // H5 下 window.uni 可能只是空壳，直接读 localStorage 做故障注入，避免整条上传卡死
      const injected = readMockFailFlag()
      setTimeout(() => {
        void (async () => {
          try {
            if (injected) {
              reject(new Error('网络异常，上传失败'))
              return
            }
            item.progress = 80
            notify()
            const url = await toMockImageUrl(item.localPath)
            resolve({
              fileKey: url,
              fileName: item.name,
              fileUrl: url,
            })
          }
          catch (err) {
            reject(err instanceof Error ? err : new Error('图片处理失败'))
          }
        })()
      }, 320)
    })
  }

  return new Promise((resolve, reject) => {
    const task = uni.uploadFile({
      url: uploadAction(),
      filePath: item.localPath,
      name: 'file',
      // C8/历史：folder(1~20) + fileName；不再发 folderType/fileType
      formData: buildUploadFormData(uploadFolder.value, item.name),
      header: buildUploadHeader(),
      success: (res) => {
        if (res.statusCode && res.statusCode >= 400) {
          reject(new Error(`上传失败（HTTP ${res.statusCode}）`))
          return
        }
        try {
          const parsed = typeof res.data === 'string' ? JSON.parse(res.data) : res.data
          resolve(resolveUploadFile(parsed, item.name))
        }
        catch (err) {
          reject(err instanceof Error ? err : new Error('上传返回解析失败'))
        }
      },
      fail: () => reject(new Error('网络异常，上传失败')),
    })
    item.task = task
    task.onProgressUpdate((res) => {
      item.progress = Math.max(1, Math.min(99, res.progress || 0))
      notify()
    })
  })
}

/**
 * mock 上传：临时文件（H5 是 blob:）→ 压缩后的 data URL。
 *
 * 非浏览器端或转换失败时原样返回路径，保证「选图 → 预览 → 删除」不中断。
 */
async function toMockImageUrl(path: string, maxEdge = 900, quality = 0.6): Promise<string> {
  if (path.startsWith('data:'))
    return path
  const globalScope = globalThis as any
  const doc = globalScope.document
  const ImageCtor = globalScope.Image
  if (!doc || !ImageCtor)
    return path

  try {
    const image = await new Promise<any>((resolve, reject) => {
      const img = new ImageCtor()
      const timer = setTimeout(() => reject(new Error('图片读取超时')), 2500)
      img.onload = () => {
        clearTimeout(timer)
        resolve(img)
      }
      img.onerror = () => {
        clearTimeout(timer)
        reject(new Error('图片加载失败'))
      }
      img.src = path
    })
    const scale = Math.min(1, maxEdge / Math.max(image.width || 1, image.height || 1))
    const canvas = doc.createElement('canvas')
    canvas.width = Math.max(1, Math.round((image.width || 1) * scale))
    canvas.height = Math.max(1, Math.round((image.height || 1) * scale))
    const context = canvas.getContext('2d')
    if (!context)
      return path
    context.drawImage(image, 0, 0, canvas.width, canvas.height)
    return String(canvas.toDataURL('image/jpeg', quality))
  }
  catch {
    return path
  }
}

function remove(index: number) {
  const item = items.value[index]
  if (!item || props.readOnly || props.disabled)
    return
  if (item.status === 'uploading') {
    item.task?.abort?.()
    queue = queue.filter(queued => queued.uid !== item.uid)
  }
  items.value.splice(index, 1)
  syncModel()
  notify()
}

function retry(item: UploadItem) {
  if (props.readOnly || props.disabled || item.status !== 'failed')
    return
  item.retryCount = 0
  item.status = 'uploading'
  enqueue(item)
  notify()
}

function onTileClick(item: UploadItem) {
  if (item.status === 'failed') {
    retry(item)
    return
  }
  if (item.status !== 'success')
    return
  const urls = items.value
    .map(entry => entry.status === 'success' ? (entry.localPath || entry.fileKey) : '')
    .filter(Boolean) as string[]
  const current = item.localPath || item.fileKey || ''
  if (!urls.length)
    return
  uni.previewImage({ urls, current })
}

function retryAll() {
  const failed = items.value.filter(item => item.status === 'failed')
  if (!failed.length)
    return
  for (const item of failed) {
    item.retryCount = 0
    item.status = 'uploading'
    enqueue(item)
  }
  notify()
  if (failed.length)
    toast.info({ msg: '正在重试失败图片', duration: 1200 })
}

defineExpose({ retryAll, counts: { successCount, uploadingCount, failedCount } })
</script>

<template>
  <view class="upload" :class="[customClass, variant === 'card' ? 'upload--card' : '', { 'upload--plain': hideHead }]">
    <view v-if="!hideHead" class="upload__head">
      <!-- card 形态（原型 .up-head）：`*` 在标题前（::before），表头不显示计数 -->
      <text
        v-if="variant === 'card'"
        class="upload__title"
        :class="{ 'is-required': required }"
      >
        {{ label }}
      </text>
      <text v-else class="upload__title">
        {{ label }}
        <text v-if="required" class="upload__required">
          *
        </text>
      </text>
      <view v-if="variant !== 'card'" class="upload__count">
        <text>{{ successCount }}/{{ max }}</text>
        <text v-if="uploadingCount" class="upload__count-loading">
          · 上传中 {{ uploadingCount }}
        </text>
        <text v-if="failedCount" class="upload__count-failed">
          · {{ failedCount }} 张失败
        </text>
      </view>
    </view>
    <text v-if="tip" class="upload__tip">
      {{ tip }}
    </text>

    <view class="upload__grid">
      <view
        v-for="(item, index) in items"
        :key="item.uid"
        class="upload__tile"
        :class="{ 'is-failed': item.status === 'failed', 'is-uploading': item.status === 'uploading' }"
        @click="onTileClick(item)"
      >
        <image
          v-if="item.localPath"
          :src="item.localPath"
          mode="aspectFill"
          class="upload__image"
        />
        <view v-if="item.status === 'uploading'" class="upload__mask">
          <text class="upload__mask-text">
            {{ item.progress }}%
          </text>
          <view class="upload__progress">
            <view class="upload__progress-bar" :style="{ width: `${item.progress}%` }" />
          </view>
        </view>
        <view v-else-if="item.status === 'failed'" class="upload__mask upload__mask--failed">
          <text class="upload__mask-text">
            上传失败
          </text>
          <text class="upload__retry">
            重试
          </text>
        </view>
        <view
          v-if="!readOnly && !disabled"
          class="upload__remove"
          @click.stop="remove(index)"
        >
          ×
        </view>
      </view>

      <view v-if="canAdd" class="upload__tile is-add" @click="choose">
        <text class="upload__plus">
          +
        </text>
      </view>
    </view>

    <view v-if="failedCount" class="upload__fail-tip">
      <text>{{ failedCount }} 张图片上传失败，点瓦片可重试</text>
      <text class="upload__retry-all" @click="retryAll">
        全部重试
      </text>
    </view>
  </view>
</template>

<style scoped>
.upload {
  padding: 14px 16px;
  background: #fff;
  border-radius: 10px;
}

.upload--plain {
  padding: 0;
  background: transparent;
  border-radius: 0;
}

/* card 形态（原型 .up-card / .up-head / .up-grid） */
.upload--card {
  padding: 0;
  margin-bottom: 12px;
  overflow: hidden;
  border-radius: 10px;
}

.upload--card .upload__head {
  padding: 14px;
  border-bottom: 1px solid #f0f0f0;
}

.upload--card .upload__title.is-required::before {
  margin-right: 2px;
  color: #f5222d;
  content: '*';
}

.upload--card .upload__grid {
  padding: 16px 14px;
  margin-top: 0;
}

.upload--card .upload__plus {
  color: #bbb;
}

.upload--card .upload__tip {
  padding: 10px 14px 0;
  margin-top: 0;
}

.upload--card .upload__fail-tip {
  margin: 0 14px 14px;
}

.upload__head {
  display: flex;
  align-items: center;
  justify-content: space-between;
}

.upload__title {
  font-size: 16px;
  font-weight: 700;
  color: #222;
}

.upload__required {
  margin-left: 2px;
  color: #f5222d;
}

.upload__count {
  font-size: 12px;
  color: #bbb;
}

.upload__count-loading {
  margin-left: 4px;
  color: #2d7aff;
}

.upload__count-failed {
  margin-left: 4px;
  color: #f5222d;
}

.upload__tip {
  display: block;
  margin-top: 6px;
  font-size: 12px;
  color: #bbb;
}

.upload__grid {
  display: flex;
  flex-wrap: wrap;
  gap: 12px;
  margin-top: 12px;
}

.upload__tile {
  position: relative;
  width: 84px;
  height: 84px;
  overflow: visible;
  background: #dfe6ef;
  border-radius: 6px;
}

.upload__image {
  width: 100%;
  height: 100%;
  border-radius: 6px;
}

.upload__tile.is-add {
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: center;
  gap: 2px;
  background: #f4f5f7;
  border: 1px solid #ededf0;
}

.upload__plus {
  font-size: 28px;
  line-height: 28px;
  color: #999;
}

.upload__mask {
  position: absolute;
  inset: 0;
  display: flex;
  flex-direction: column;
  align-items: center;
  justify-content: center;
  gap: 6px;
  background: rgba(0, 0, 0, 0.45);
  border-radius: 6px;
}

.upload__mask--failed {
  background: rgba(0, 0, 0, 0.55);
}

.upload__mask-text {
  font-size: 12px;
  color: #fff;
}

.upload__retry {
  padding: 2px 8px;
  font-size: 12px;
  color: #fff;
  border: 1px solid rgba(255, 255, 255, 0.8);
  border-radius: 10px;
}

.upload__progress {
  width: 60px;
  height: 3px;
  overflow: hidden;
  background: rgba(255, 255, 255, 0.3);
  border-radius: 2px;
}

.upload__progress-bar {
  height: 100%;
  background: #fff;
  transition: width 0.2s;
}

.upload__remove {
  position: absolute;
  top: -7px;
  right: -7px;
  width: 18px;
  height: 18px;
  font-size: 13px;
  line-height: 18px;
  color: #fff;
  text-align: center;
  background: rgba(0, 0, 0, 0.55);
  border-radius: 50%;
}

.upload__fail-tip {
  display: flex;
  align-items: center;
  justify-content: space-between;
  padding: 8px 10px;
  margin-top: 10px;
  font-size: 12px;
  color: #f5222d;
  background: #fff1f0;
  border-radius: 6px;
}

.upload__retry-all {
  color: #2d7aff;
}

.dark .upload {
  background: var(--wot-dark-background2, #1a1a1a);
}

.dark .upload__title {
  color: rgba(255, 255, 255, 0.9);
}

.dark .upload__tile.is-add {
  background: rgba(255, 255, 255, 0.06);
  border-color: rgba(255, 255, 255, 0.12);
}

.dark .upload__fail-tip {
  background: rgba(245, 34, 45, 0.14);
}
</style>
