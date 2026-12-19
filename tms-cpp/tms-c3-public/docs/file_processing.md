# 文件处理模块接口（c3-public）

> 本文档记录 `tms-c3-public` 文件处理模块统一后的接口契约，目标与 `c8-new` 分支的 `tms-c8-common` 文件模块保持一致。

## 1. 接口总览

| Method | Path | 参数 | 鉴权 | 成功响应 |
|---|---|---|---|---|
| POST | `/app/common/file/upload` | multipart：`file`（binary，必填）、`folderType`（1/2，必填） | 是 | JSON 信封，`data` 为文件对象 |
| GET | `/app/common/file/query-by-key` | query：`fileKey`（必填） | 是 | JSON 信封，`data` 为完整 URL 字符串 |
| GET | `/app/common/file/download` | query：`fileKey`（必填） | 是 | 二进制流 |

已删除：`GET /app/common/file/geturl`。
`query-by-key` 不再返回文件二进制，而是返回可访问的文件 URL；文件下载统一走 `/app/common/file/download`。

## 2. 上传

请求：

```http
POST /app/common/file/upload
Authorization: Bearer <token>
Content-Type: multipart/form-data

file=<binary>; filename="test.jpg"
folderType=1
```

成功响应：

```json
{
  "code": 10000,
  "message": "操作成功",
  "data": {
    "fileId": 1234567890123456789,
    "fileKey": "group1/M00/00/00/xxx.jpg",
    "fileName": "test.jpg",
    "fileSize": 12345,
    "fileType": "jpg",
    "folderType": 1
  }
}
```

字段说明：

| 字段 | 类型 | 说明 |
|---|---|---|
| `fileId` | UInt64 | 雪花算法生成的唯一 ID |
| `fileKey` | String | FastDFS 文件 key |
| `fileName` | String | 文件名（从 multipart 的 filename 派生） |
| `fileSize` | Int32 | 文件大小（字节） |
| `fileType` | String | 小写扩展名；无法识别时为 `unknown` |
| `folderType` | Int32 | 1 通用 / 2 货主相关 |

## 3. 查询文件 URL

```http
GET /app/common/file/query-by-key?fileKey=group1/M00/00/00/xxx.jpg
Authorization: Bearer <token>
```

成功响应：

```json
{
  "code": 10000,
  "message": "success",
  "data": "http://192.168.200.128:8888/group1/M00/00/00/xxx.jpg"
}
```

URL 由 `http://` + `fastdfs.nginx-servers` 的首个 `host:port` + `/` + `fileKey` 组成；要求 `t_file` 中存在该 `file_key`。

## 4. 下载文件

```http
GET /app/common/file/download?fileKey=group1/M00/00/00/xxx.jpg
Authorization: Bearer <token>
```

成功：HTTP 200，`Content-Type: application/octet-stream`，`Content-Disposition: attachment; ...`，body 为文件字节。

## 5. 错误码

| 场景 | HTTP | 响应体 | code |
|---|---|---|---|
| 上传：`Content-Type` 非 multipart | 200 | JSON 信封 | 9996 |
| 上传：缺 `file`/`folderType`、`folderType` 非 1/2、文件名非法、`creatorId` 非法、文件 > 50MB | 200 | JSON 信封 | 9995 |
| 上传：FastDFS/DB/SnowFlake 失败 | 200 | JSON 信封 | 9994 |
| 查询：`fileKey` 为空/非法 | 200 | JSON 信封 | 9995 |
| 查询：`t_file` 无记录 | 200 | JSON 信封 | 9999 |
| 查询：配置/其他异常 | 200 | JSON 信封 | 9994 |
| 下载：无鉴权（全局拦截器优先） | 200 | JSON `{code:401,...}` | 401 |
| 下载：`fileKey` 为空/非法 | 400 | 纯文本 `Invalid fileKey` | — |
| 下载：`t_file` 无记录 | 404 | 纯文本 `File is unavailable` | — |
| 下载：FastDFS/存储失败 | 502 | 纯文本 `File storage is unavailable` | — |
| 下载：其他异常 | 500 | 纯文本 `Server error` | — |

## 6. 验证命令

```bash
# 上传
curl -X POST http://localhost:8090/app/common/file/upload \
  -H "Authorization: Bearer $TOKEN" \
  -F "file=@test.jpg" -F "folderType=1"

# 查询 URL
curl "http://localhost:8090/app/common/file/query-by-key?fileKey=group1/M00/00/00/xxx.jpg" \
  -H "Authorization: Bearer $TOKEN"

# 下载
curl -o out.bin "http://localhost:8090/app/common/file/download?fileKey=group1/M00/00/00/xxx.jpg" \
  -H "Authorization: Bearer $TOKEN"

# 旧接口应 404
curl -i "http://localhost:8090/app/common/file/geturl?filekey=..." -H "Authorization: Bearer $TOKEN"
```

## 7. 说明

- 无数据库结构变更，沿用 `t_file` 现有列与 `uk_file_key` 唯一索引。
- `FileDO.fileSize` 保持 `int32_t`（c3 的 `t_file.file_size` 为 `INT`）。
- 下载继续使用 c3 现有 FastDFS 原生下载；Windows 下受现有 5 MiB 缓冲限制。
- 构建后需重新 configure 或手动复制，确保运行目录的 `zh-dict.yaml` 为最新。
