# 通知公告

路径：`/business/oa/notice`（企业办公 → 通知/公告）
组件：`NoticeListPage.vue`，接口：`src/apis/notify`（J7-NOTIFY，http://114.215.187.14:10002/notify/doc.html）

## 已接接口

| 场景 | 接口 |
| --- | --- |
| 列表（分页 + 标题模糊 + 类型筛选） | `POST /notice/page/query` |
| 详情 | `GET /notice/detail/{noticeId}` |
| 已读（累计阅读次数） | `GET /notice/read/{noticeId}` |

页签「全部 / 公告 / 动态」对应 `noticeTypeId`：1 公告、2 动态。
正文优先渲染后端 `contentHtml`，为空时回退 `contentText`。

## 注意

- 正文用 `v-html` 渲染自家后台编辑器的 HTML；若担心 XSS，接 `DOMPurify` 清洗后再渲染。
- 站内消息（`/msg/page/query`、`/msg/unread/count`、`/msg/read`）已在 `src/apis/notify` 封装好，
  顶部铃铛红点可后续接上，页面暂无入口。
- 该服务的查询接口目前无需 token 即可返回 10000，但数据为空；有数据后页面直接可用。