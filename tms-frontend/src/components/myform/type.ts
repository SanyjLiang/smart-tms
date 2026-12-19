import type { FormItemRule, FormRules } from 'element-plus'
import type { Arrayable } from 'element-plus/es/utils'
import type { MyFormBaseProps } from './props/formbase'

/**
 * 自定义表单属性模型，注意：这里将rule和model属性剥离出去，方便操作
 * //FIXME 可根据需要扩充字段，可扩充字段来源：https://element-plus.org/zh-CN/component/form.html#form-attributes
 */
export interface MyFormAttr {
  /** 搜索栏默认显示的字段个数（MySearch 使用，超出后折叠） */
  'show-count'?: number
  /** 行内表单模式 */
  inline?: boolean
  /** 是否禁用表单内所有组件 */
  disabled?: boolean
  /** 用于控制该表单内组件的尺寸 */
  size?: 'large' | 'default' | 'small' | ''
  /** 表单域标签的位置， 当设置为left或right时，则也需要设置label-width属性 */
  'label-position'?: 'left' | 'right' | 'top'
  /** 标签单元格宽度，如 '120px'，默认 120px */
  'label-width'?: string | number
  /** 表单域标签的后缀 */
  'label-suffix'?: string
}

/**
 * 表单控件类型
 */
export type MyFormItemType =
  /** 文本输入 */
  | 'input'
  /** 多行文本 */
  | 'textarea'
  /** 数字输入 */
  | 'number'
  /** 静态下拉 */
  | 'select'
  /** 级联选择 */
  | 'cascader'
  /** 级联面板 */
  | 'cascader-panel'
  /** 日期时间选择 */
  | 'date'
  /** 开关 */
  | 'switch'
  /** 单个复选框 */
  | 'checkbox'
  /** 复选框组 */
  | 'checkbox-group'
  /** 单个单选框 */
  | 'radio'
  /** 单选框组 */
  | 'radio-group'
  /** 文件（默认由插槽接管，框架里留出位置） */
  | 'file'
  /** 实体选择（远程/静态选项，对应 EntitySelect） */
  | 'entity'
  /** 货主选择（对应 ShipperSelect，支持编辑回显） */
  | 'shipper'
  /** 字典选择（对应 DictSelect） */
  | 'dict'
  /** 枚举选择（对应 EnumSelect） */
  | 'enum'
  /** 树选择（对应 TreeSelect） */
  | 'tree'
  /** 费用项目选择（对应 CostItemSelect） */
  | 'cost-item'

/**
 * 自定义表单域属性模型
 * //FIXME 可根据需要扩充字段，可扩充字段来源：https://element-plus.org/zh-CN/component/form.html#formitem-attributes
 */
export interface MyFormItemAttr {
  /** 表单域组件类型 //FIXME 扩充其他表单组件需要在这里添加类型 */
  type: MyFormItemType
  /** 表单组件属性 */
  fprops?: MyFormBaseProps & Record<string, any>
  /** 对应model的键名，对应表单数据中的字段名称 */
  prop: string
  /** 表单域的标签 */
  label?: string
  /** 是否为必填项，如不设置，则会根据校验规则确认 */
  required?: boolean
  /** 表单域的提示信息 */
  rules?: Arrayable<FormItemRule>
  /** 用于控制该表单域下组件的默认尺寸 */
  size?: 'large' | 'default' | 'small' | ''
  /** 表单域标签的位置， 当设置为left或right时，则也需要设置label-width属性 */
  'label-position'?: 'left' | 'right' | 'top'
  /** 标签的长度,例如 '50px'，可以使用 auto */
  'label-width'?: string | number
  /** 所属分组名称，同一分组的字段会渲染在同一张卡片里，不填则为默认分组 */
  group?: string
  /** 占用列数，1 表示一组“标签+控件”，默认 1 */
  span?: number
  /** 标签右侧的提示文案 */
  tip?: string
  /** 是否隐藏该表单项（可传入函数根据表单数据动态判断） */
  hidden?: boolean | ((model: Record<string, any>) => boolean)
}

/**
 * 自定义表单组件属性模型
 * 用于自定义表单组件（MyForm）传递属性和数据的模型
 */
export interface MyFormProps<T> {
  /** 表单数据，与 v-model 等价，推荐新代码使用 model-value */
  model: T
  /** 表单数据（v-model 形式，优先于 model 使用） */
  modelValue?: T
  /** 表单域数据 */
  items: MyFormItemAttr[]
  /** 组件标题 */
  formtitle?: string
  /** 表单属性 */
  formattr?: MyFormAttr
  /** 表单验证规则 */
  rules?: FormRules
  /** 是否显示返回按钮，默认显示 */
  showback?: boolean
  /** 是否显示重置按钮，默认显示 */
  showreset?: boolean
  /** 提交按钮显示文字, 默认为 提交 */
  submittext?: string
  /** 是否禁用默认before-close逻辑，默认不禁用 */
  disableBeforeClose?: boolean
  /** 是否显示卡片头部，默认显示 */
  showheader?: boolean
  /** 是否显示底部按钮栏，默认显示 */
  showfooter?: boolean
  /** 是否使用带边框的表格式布局，默认开启（与原型一致） */
  bordered?: boolean
  /** 每行显示的表单项个数（1 组 = 标签 + 控件），默认 3 */
  columns?: number
}

//FIXME 扩充其他表单组件需要在这里新增对应的扩展属性接口定义导出
export type { MyFormBaseProps }
export type { MyFormInputProps, MyFormInputNumberProps } from './props/input'
export type {
  MyFormSelectProps,
  MyFormSelectOption,
  MyFormCascaderProps,
  MyFormCascaderPanelProps
} from './props/select'
export type { MyFormDatePickerProps } from './props/date'
export type { MyFormCheckBoxProps, MyFormCheckBoxGroupProps } from './props/checkbox'
export type { MyFormRadioBoxProps, MyFormRadioBoxGroupProps } from './props/radio'

/** 多行文本框属性 */
export interface MyFormTextareaProps extends MyFormBaseProps {
  /** 行数 */
  rows?: number
  /** 最大输入长度 */
  maxlength?: number
  /** 是否显示字数统计 */
  'show-word-limit'?: boolean
  /** 是否自适应高度，也可传入最小/最大行数 */
  autosize?: boolean | { minRows?: number; maxRows?: number }
}

/** 开关属性 */
export interface MyFormSwitchProps extends MyFormBaseProps {
  /** 打开时的文字 */
  'active-text'?: string
  /** 关闭时的文字 */
  'inactive-text'?: string
  /** 打开时的值 */
  'active-value'?: string | number | boolean
  /** 关闭时的值 */
  'inactive-value'?: string | number | boolean
}

/** 选项统一结构 */
export interface MyFormOption {
  /** 选项值 */
  value: string | number
  /** 显示文本 */
  label: string
  /** 是否禁用 */
  disabled?: boolean
  /** 原始数据，用于 change 事件回传完整对象 */
  raw?: Record<string, any>
}

/**
 * 实体选择属性（对应 EntitySelect）
 * 业务只需提供数据源与字段映射，组件负责加载、搜索、回显和联动重查
 */
export interface MyFormEntityProps extends MyFormBaseProps {
  /** 值字段名，默认 id */
  valueKey?: string
  /** 显示字段名，默认 name */
  labelKey?: string
  /** 是否多选 */
  multiple?: boolean
  /** 静态选项 */
  options?: Array<Record<string, any>>
  /** 异步数据源，返回数组；支持 Promise 与普通数组 */
  loadOptions?: (
    params?: Record<string, any>
  ) => Promise<Array<Record<string, any>>> | Array<Record<string, any>>
  /** 联动参数，变化时会重新查询并清理失效值 */
  params?: Record<string, any>
  /** 是否远程搜索（输入关键字触发 loadOptions） */
  remote?: boolean
  /** 远程搜索参数名，默认 keyword */
  searchKey?: string
  /** 无值时是否自动选中第一项，默认关闭 */
  defaultFirst?: boolean
}

/** 字典选择属性（对应 DictSelect） */
export interface MyFormDictProps extends MyFormBaseProps {
  /** 字典编码 */
  code?: string
  /** 字典项，传入后不再请求后端（便于离线调试） */
  items?: Array<{ id: string; label: string; code?: string }>
  /** 使用字典项的哪个字段作为值，默认 id */
  itemValueKey?: 'id' | 'code'
  /** 是否多选 */
  multiple?: boolean
}

/** 枚举选项：数组或 { 值: 文本 } 对象 */
export type MyFormEnumOptions =
  | Array<{ value: string | number; label: string; disabled?: boolean }>
  | Record<string, string>

/** 枚举选择属性（对应 EnumSelect） */
export interface MyFormEnumProps extends MyFormBaseProps {
  /** 枚举选项 */
  options?: MyFormEnumOptions
  /** 是否多选 */
  multiple?: boolean
}

/** 树选择属性（对应 TreeSelect） */
export interface MyFormTreeProps extends MyFormBaseProps {
  /** 树数据 */
  data?: Array<Record<string, any>>
  /** 节点唯一字段，默认 id */
  nodeKey?: string
  /** 节点显示字段，默认 name */
  labelKey?: string
  /** 子节点字段，默认 children */
  childrenKey?: string
  /** 是否多选 */
  multiple?: boolean
  /** 是否允许选择父节点（父子不关联），默认 false */
  checkStrictly?: boolean
  /** 是否只能选择叶子节点，默认 false */
  onlyLeaf?: boolean
  /** 是否可筛选 */
  filterable?: boolean
  /** 是否默认展开全部 */
  defaultExpandAll?: boolean
  /** 懒加载子节点方法 */
  load?: (node: Record<string, any>, resolve: (data: Array<Record<string, any>>) => void) => void
}
