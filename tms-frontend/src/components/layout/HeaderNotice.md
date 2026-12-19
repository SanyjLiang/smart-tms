# HeaderNotice 顶部通知铃铛

顶部栏的通知入口，展示未读角标，点击展开消息面板。

## 特性
- **未读角标**：未读数量大于 0 时显示，超过 99 显示为 99+。
- **消息面板**：点击铃铛展开下拉浮层，列出通知条目。
- **已读标记**：点击条目触发 `read` 事件，面板内提供「全部已读」。
- **空状态**：没有通知时展示「暂无通知」空状态。
- **加载状态**：数据加载中展示加载提示。

> 说明：原型图只提供了铃铛入口，消息面板的展开内容没有参考图，本组件的交互按常规通知中心设计。

## Props
| 参数 | 说明 | 类型 | 默认值 |
| --- | --- | --- | --- |
| notices | 通知列表 | NoticeItem[] | [] |
| unread | 未读数量 | number | 0 |
| loading | 是否正在加载 | boolean | false |

## Events
| 事件 | 说明 | 参数 |
| --- | --- | --- |
| read | 点击某条通知 | string（通知唯一标识） |
| readAll | 标记全部已读 | - |
| more | 查看更多通知 | - |

## 使用示例
```vue
<template>
  <HeaderNotice :notices="notices" :unread="unreadCount" @read="handleRead" @read-all="handleReadAll" />
</template>

<script setup lang="ts">
import { storeToRefs } from 'pinia'
import HeaderNotice from '@/components/layout/HeaderNotice.vue'
import { useNoticeStore } from '@/stores/notice'

const noticeStore = useNoticeStore()
const { notices, unreadCount } = storeToRefs(noticeStore)
</script>
```
