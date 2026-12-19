/**
 * 菜单图标翻译表
 *
 * 后端 t_menu.icon 字段保存的是 Ant Design 体系的图标名（例如 CopyOutlined），
 * 而前端使用的是 Element Plus 的图标（CopyDocument、Setting 等），两套命名并不相同，
 * 直接透传给 <component :is="..."> 会因为找不到同名组件而渲染成空白。
 *
 * 这里维护两者的对应关系；后端出现未收录的图标名时统一回退到默认图标，
 * 保证侧边菜单永远不会出现空白图标。
 *
 * ⚠️ 约定：自定义样式类名不要用 `icon-` 前缀。
 * @form-create/designer 会在运行时注入一段全局样式，内含 @font-face{font-family:fc-icon}
 * 与 250+ 条 `.icon-xxx:before{content:"\eXXX"}` 规则（字体图标库）。
 * 类名恰好等于某个 `icon-xxx` 的元素会被命中并多生成一个伪元素；
 * fc-icon 的字体文件用的是相对路径 fonts/fc-icons.woff，构建后失效、字体永远加载不出来，
 * 该字符由系统字体兜底渲染，视觉上就是一个空心方块。
 */
import {
  Aim,
  ArrowDownBold,
  ArrowLeft,
  ArrowRight,
  ArrowUpBold,
  Back,
  Baseball,
  Bell,
  BellFilled,
  Box,
  Briefcase,
  Calendar,
  Cellphone,
  ChatDotRound,
  ChatLineRound,
  Check,
  CircleClose,
  Close,
  CloseBold,
  Cloudy,
  Coin,
  Collection,
  Compass,
  Connection,
  CreditCard,
  DataAnalysis,
  Delete,
  Document,
  DocumentAdd,
  DocumentCopy,
  Download,
  Edit,
  Expand,
  Files,
  Finished,
  Fold,
  Folder,
  FolderOpened,
  FullScreen,
  Goods,
  Grid,
  Histogram,
  HomeFilled,
  InfoFilled,
  Key,
  List,
  Location,
  Lock,
  MapLocation,
  Menu,
  Message,
  Minus,
  Money,
  Monitor,
  Moon,
  More,
  MoreFilled,
  Notebook,
  Notification,
  Odometer,
  OfficeBuilding,
  Operation,
  PictureFilled,
  PieChart,
  Plus,
  Postcard,
  Rank,
  RefreshRight,
  Search,
  Setting,
  Ship,
  Shop,
  Stamp,
  Star,
  SwitchButton,
  Tickets,
  Tools,
  TrendCharts,
  UploadFilled,
  User,
  UserFilled,
  Van,
  Wallet,
  Warning,
  WarningFilled
} from '@element-plus/icons-vue'
import type { Component } from 'vue'

/**
 * 后端图标名到 Element Plus 图标组件的映射表
 */
export const MENU_ICON_MAP: Record<string, Component> = {
  AppstoreAddOutlined: Goods,
  AimOutlined: Aim,
  AreaChartOutlined: DataAnalysis,
  DeploymentUnitOutlined: OfficeBuilding,
  DatabaseOutlined: Coin,
  CarOutlined: Van,
  ApiOutlined: Connection,
  ApartmentOutlined: OfficeBuilding,
  ClearOutlined: Delete,
  BarcodeOutlined: Tickets,
  IdcardOutlined: Postcard,
  BuildOutlined: Tools,
  BankOutlined: CreditCard,
  AppstoreOutlined: Goods,
  BarChartOutlined: Histogram,
  AntDesignOutlined: Star,
  BorderOuterOutlined: Rank,
  MoneyCollectOutlined: Wallet,
  UserSwitchOutlined: User,
  InsuranceOutlined: Lock,
  UsergroupAddOutlined: UserFilled,
  SoundOutlined: Bell,
  IeOutlined: Monitor,
  PayCircleOutlined: Money,
  AccountBookOutlined: Tickets,
  AliyunOutlined: Cloudy,
  DollarCircleOutlined: Money,
  CalendarOutlined: Calendar,
  FullscreenExitOutlined: FullScreen,
  AlibabaOutlined: Shop,
  AndroidOutlined: Cellphone,
  ToolOutlined: Tools,
  CopyOutlined: DocumentCopy,
  SettingFilled: Setting,
  UngroupOutlined: User,
  Baseball: Baseball,
  AddLocation: Location,
  SettingOutlined: Setting,
  InsertRowRightOutlined: ArrowRight,
  AuditOutlined: Document,
  AlertFilled: WarningFilled,
  CompressOutlined: Fold,
  FieldNumberOutlined: Tickets,
  DashboardOutlined: Odometer,
  MacCommandOutlined: Monitor,
  WalletOutlined: Wallet,
  SolutionOutlined: Briefcase,
  EnvironmentOutlined: MapLocation,
  GlobalOutlined: Compass,
  PicCenterOutlined: PictureFilled,
  ContainerOutlined: Box,
  RedditOutlined: ChatDotRound,
  LogoutOutlined: SwitchButton,
  MessageOutlined: ChatDotRound,
  CalculatorOutlined: Operation,
  MailOutlined: Message,
  SkypeOutlined: ChatLineRound,
  FolderOpenOutlined: FolderOpened,
  FrownOutlined: CircleClose,
  OneToOneOutlined: Connection,
  AlignCenterOutlined: Menu,
  ControlOutlined: Operation,
  BlockOutlined: Files,
  BorderInnerOutlined: Operation,
  FullscreenOutlined: FullScreen,
  FileAddOutlined: DocumentAdd,
  FileWordOutlined: Document,
  NodeCollapseOutlined: Fold,
  NodeExpandOutlined: Expand,
  TableOutlined: Grid,
  RestOutlined: Moon,
  BorderlessTableOutlined: Grid,
  SlackOutlined: ChatDotRound,
  TransactionOutlined: Money,
  ContactsOutlined: Notebook,
  HeartOutlined: Star,
  AntCloudOutlined: Cloudy,
  InsertRowLeftOutlined: ArrowLeft,
  AlertOutlined: Warning,
  FileDoneOutlined: Finished,
  InsuranceFilled: Lock,
  AlipayOutlined: Wallet,
  PropertySafetyOutlined: Lock,
  CodeSandboxOutlined: Monitor,
  FundOutlined: Coin
}

/**
 * 全局图标名到 Element Plus 图标组件的映射表
 *
 * 后端 / Apifox mock 有两套图标命名并存：
 * 1. IconXxx —— 形如 IconSetting、IconUser，与 src/plugins/icon.ts 里注册的全局组件名一致
 * 2. XxxOutlined / XxxFilled —— 形如 SettingOutlined，是数据库 RBAC 种子的写法
 *
 * 这里同时维护两套，两种写法都能解析出正确的图标。
 * 注意不能靠剥掉 Icon 前缀来推导，个别图标在 Element Plus 里并不同名
 * （例如 IconUpload 对应的是 UploadFilled，IconReset 对应的是 RefreshRight）。
 */
export const GLOBAL_ICON_MAP: Record<string, Component> = {
  IconMenu: Menu,
  IconExpand: Expand,
  IconFold: Fold,
  IconHomeFilled: HomeFilled,
  IconSetting: Setting,
  IconOperation: Operation,
  IconUser: User,
  IconTickets: Tickets,
  IconUpload: UploadFilled,
  IconDownload: Download,
  IconSwitchButton: SwitchButton,
  IconMessage: Message,
  IconPlus: Plus,
  IconEdit: Edit,
  IconDelete: Delete,
  IconSearch: Search,
  IconCheck: Check,
  IconMore: More,
  IconMoreFilled: MoreFilled,
  IconFinished: Finished,
  IconBack: Back,
  IconClose: Close,
  IconCloseBlod: CloseBold,
  IconFullScreen: FullScreen,
  IconMinus: Minus,
  IconArrowUpBold: ArrowUpBold,
  IconArrowDownBold: ArrowDownBold,
  IconReset: RefreshRight,
  IconBell: Bell,
  IconBellFilled: BellFilled,
  IconNotification: Notification,
  IconGoods: Goods,
  IconVan: Van,
  IconBox: Box,
  IconMoney: Money,
  IconCoin: Coin,
  IconCreditCard: CreditCard,
  IconDataAnalysis: DataAnalysis,
  IconPieChart: PieChart,
  IconTools: Tools,
  IconOfficeBuilding: OfficeBuilding,
  IconDocument: Document,
  IconDocumentAdd: DocumentAdd,
  IconDocumentCopy: DocumentCopy,
  IconLock: Lock,
  IconKey: Key,
  IconGrid: Grid,
  IconCollection: Collection,
  IconStamp: Stamp,
  IconCalendar: Calendar,
  IconLocation: Location,
  IconMapLocation: MapLocation,
  IconPostcard: Postcard,
  IconBriefcase: Briefcase,
  IconWallet: Wallet,
  IconHistogram: Histogram,
  IconTrendCharts: TrendCharts,
  IconList: List,
  IconCompass: Compass,
  IconFolder: Folder,
  IconFolderOpened: FolderOpened,
  IconFiles: Files,
  IconShip: Ship,
  IconWarning: Warning,
  InfoFilled: InfoFilled
}

/**
 * 默认菜单图标（后端图标名缺失或无法识别时使用）
 *
 * 刻意不用 Menu —— Element Plus 的 Menu 图标是四个方块拼成的网格，
 * 兜底时出现会与设计效果不符，这里改用中性的文档图标。
 */
export const DEFAULT_MENU_ICON = Document

/**
 * 解析后端返回的菜单图标名
 * 同时兼容 IconXxx 与 XxxOutlined / XxxFilled 两套命名
 * @param icon 后端返回的图标名
 * @returns Element Plus 图标组件，无法识别时返回默认图标
 */
export function resolveMenuIcon(icon?: string): Component {
  if (!icon) return DEFAULT_MENU_ICON
  return GLOBAL_ICON_MAP[icon] || MENU_ICON_MAP[icon] || DEFAULT_MENU_ICON
}
