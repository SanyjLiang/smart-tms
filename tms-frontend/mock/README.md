# 开发环境 Mock API

用于真实网关未启动时，在本地预览货主列表、登录和菜单。

## 启用

在 `tms-frontend/.env.development.local` 中添加：

```env
VITE_USE_MOCK_API=true
```

然后重启：

```bash
pnpm dev
```

登录账号：`admin / 123456`

## 关闭

把 `VITE_USE_MOCK_API` 改成 `false`，或删除 `.env.development.local`，再重启 dev server。

关闭后 `/api` 会继续走 `vite.config.ts` 里配置的代理目标，联调时把代理改成真实网关即可。

## 覆盖的接口

- `POST /api/login/auth-login`
- `GET /api/login/current-user`
- `GET /api/login/get-menus`
- `POST /api/login/refresh-token`
- `GET /api/shipper/queryShipperList`
- `GET /api/shipper/queryShipperNames`
- `GET /api/shipper/detail/{shipperId}`

Mock 仅用于本地开发，不会进入生产构建。
