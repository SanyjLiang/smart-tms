/**
 * 登录 / 权限 / 菜单相关类型
 * 字段与后端 j1.openapi.json 对齐（登录-管理端、系统设置-菜单管理、个人中心）
 */

/**
 * 授权登录响应数据对象（Oauth2TokenDTO）
 */
export interface Oauth2TokenDTO {
  /** 访问令牌 */
  token: string
  /** 刷新令牌 */
  refreshToken: string
  /** 访问令牌头前缀 */
  tokenHead: string
}

/**
 * 账号登录请求（LoginDTO）
 * 后端以 application/json 接收；enterpriseId 由 GET /login/enterprise 返回
 */
export interface LoginDTO {
  /** 企业ID，由获取企业信息接口返回 */
  enterpriseId: number
  /** 登录账号 */
  username: string
  /** 登录密码 */
  password: string
  /** 验证码唯一标识，由获取验证码接口返回 */
  captchaUuid?: string
  /** 用户输入的验证码 */
  captchaCode?: string
}

/**
 * 图形验证码（CaptchaVO）
 */
export interface CaptchaVO {
  /** 验证码唯一标识，校验时回传 */
  uuid: string
  /** 验证码图片 Base64 内容 */
  imageBase64: string
  /** 验证码有效期，单位秒 */
  expireSeconds?: number
}

/**
 * 企业信息（LoginEnterpriseVO），登录页用于取 enterpriseId
 */
export interface LoginEnterpriseVO {
  /** 企业ID */
  enterpriseId: number
  /** 企业名称 */
  enterpriseName: string
  /** 企业简称 */
  enterpriseShortName?: string
  /** 企业 Logo 地址 */
  enterpriseLogo?: string
  /** 域名列表，多个域名以逗号分隔 */
  domainName?: string
  /** 企业类型 1 非网络货运平台企业 2 网络货运平台企业 */
  type?: number
  /** 站点名称 */
  websiteName?: string
  /** 站点描述 */
  websiteDesc?: string
}

/**
 * 权限资源（PermissionVO），用于前端按钮显隐
 */
export interface PermissionVO {
  /** 权限编码，前端按钮显隐指令比对用 */
  code: string
  /** 权限名称（按钮文案） */
  name: string
  /** 归属菜单编号 */
  menuId: number
}

/**
 * 当前登录用户（LoginVO）
 */
export interface LoginVO {
  /** 用户唯一编号 */
  id: string
  /** 登录账号 */
  username: string
  /** 用户姓名 */
  actualName?: string
  /** 登录用户类型 */
  userType: string
  /** 所属企业ID */
  enterpriseId?: number
  /** 所属企业名称 */
  enterpriseName?: string
  /** 性别 0男 1女 2其他 */
  gender?: number
  /** 手机号码 */
  phone?: string
  /** 是否启用 1启用 0禁用 */
  isEnabled?: string
  /** 用户角色列表 */
  roles?: string[]
  /** 用户权限列表，用于前端按钮渲染与显隐 */
  perms?: PermissionVO[]
}

/**
 * 前端展示用的用户信息（在 LoginVO 基础上补头像兜底）
 */
export interface UserInfo extends LoginVO {
  /** 头像地址（后端暂未下发，前端使用默认头像） */
  avatar?: string
}

/**
 * 菜单节点（MenuTreeVO）
 * 后端按当前用户授权返回菜单树，包含目录（1）、菜单（2）与功能点（3）
 */
export interface Menu {
  /** 菜单ID（后端为 integer，本地兜底菜单可用字符串） */
  id: number | string
  /** 菜单名称 */
  text: string
  /** 图标名（IconXxx 命名，前端统一经 resolveMenuIcon 解析） */
  icon?: string
  /** 路由地址 */
  href?: string
  /** 前端组件路径（仅后端记录，前端路由静态注册，不参与渲染） */
  component?: string
  /** 菜单类型 1目录 2菜单 3功能点 */
  menuType?: number
  /** 父级菜单编号 */
  pid?: number | string
  /** 接口权限字符串 */
  perms?: string
  /** 权限标识 */
  permsIdentifier?: string
  /** 是否为平台端菜单 0否 1是 */
  platformFlag?: number
  /** 显示顺序 */
  sort?: number
  /** 显示状态 1显示 0隐藏 */
  visibleFlag?: number
  /** 子节点 */
  children?: Menu[]
}
