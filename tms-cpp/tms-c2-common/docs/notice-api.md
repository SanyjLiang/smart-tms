# 通知公告查询接口（c2-common）

## 当前接口（C8）

| 用途 | 请求 | 查询参数 |
| --- | --- | --- |
| 列表 | `GET /app/common/notice/query-all` | 必填 `noticePushType`（1 或 2）、`pageIndex`、`pageSize`，可选 `title`、`noticeTypeId` |
| 详情 | `GET /app/common/notice/query-one` | 必填 `noticeId` |

请求头携带 `Authorization: Bearer <token>`。详情中的公告正文为 `contentText`，附件为 `attachment`。

完整的请求和响应模型见本服务的 `/api-docs/oas-3.0.0.json`。

<details>
<summary>旧版 C2 接口（已停用，仅供迁移对照）</summary>

> 所属模块：`tms-c2-common`
> 分支：`c2-driver-api-winksong`（基于最新 `c2`）
> 负责人：winksong
>
> 说明：本模块只负责**查询类**接口（列表 + 详情），字段对应数据库 `t_notice`。

## 1. 获取通知公告列表

- **方法 / 路径**：`GET /notice/list`
- **Swagger 标签**：通知公告接口
- **Controller**：`controller/notice/NoticeController.h`

### 请求参数（Query，均可选）

| 参数 | 类型 | 说明 |
| --- | --- | --- |
| noticeId | string | 通知公告ID |
| enterpriseId | string | 企业ID |
| noticeTypeId | int | 类型：1公告 2动态 |
| noticePushType | int | 推送类型：1平台推送 2司机推送 |
| title | string | 标题（模糊） |
| publishTimeStart | string | 发布时间起 |
| publishTimeEnd | string | 发布时间止 |
| pageIndex | uint64 | 页码，默认 1 |
| pageSize | uint64 | 每页条数，默认 10 |

### 响应示例

```json
{
  "code": 200,
  "message": "success",
  "data": {
    "pageIndex": 1,
    "pageSize": 5,
    "total": 1,
    "pages": 1,
    "rows": [
      {
        "noticeId": "1000000000000001",
        "noticeTypeId": "1",
        "noticePushType": 1,
        "enterpriseId": "10001",
        "title": "关于2026年冬季安全培训的通知",
        "publishTime": "2026-11-20 09:00:00",
        "source": "安全管理部",
        "author": "admin",
        "documentNumber": "安全发〔2026〕36号",
        "pageViewCount": 128,
        "userViewCount": 56
      }
    ]
  }
}
```

## 2. 获取通知公告详情

- **方法 / 路径**：`GET /notice/detail?id=1000000000000001`
- **Swagger 标签**：通知公告接口

### 请求参数（Query）

| 参数 | 类型 | 必填 | 说明 |
| --- | --- | --- | --- |
| id | string | 是 | 通知公告ID |

### 响应示例

`data` 为完整公告对象，字段对应数据库 `t_notice`：`noticeId`、`noticeTypeId`、`noticePushType`、`enterpriseId`、`title`、`allVisibleFlag`、`scheduledPublishFlag`、`publishTime`、`contentText`、`contentHtml`、`attachment`、`pageViewCount`、`userViewCount`、`source`、`author`、`documentNumber`、创建人与创建/更新时间等（详见 `domain/dto/notice/NoticeDTO.h`）。

## 文件清单

```
tms-cpp/tms-c2-common/
├── controller/notice/NoticeController.h/.cpp
├── domain/query/notice/NoticeQuery.h
├── domain/dto/notice/NoticeDTO.h
├── domain/vo/notice/NoticeVO.h
├── controller/Router.cpp                    (已注册 NoticeController)
└── zh-dict.yaml                             (已补充中文词条)
```

## 自测

1. 启动 `tms-c2-common` 服务，打开 `http://localhost:8090/swagger/ui`。
2. 找到「通知公告接口」标签，应看到 `/notice/list` 与 `/notice/detail`。
3. 当前 `execList` / `execDetail` 返回示例数据；接 DAO 后把 TODO 替换为真实查询即可。

</details>
