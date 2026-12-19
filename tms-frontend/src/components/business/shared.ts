/**
 * 业务通用组件共享工具
 * 说明：这里的工具只处理数据，不包含任何业务接口调用
 */

/** 业务主键类型 */
export type BusinessKey = string | number

/** 宽松的业务数据模型 */
export type BusinessRecord = Record<string, any>

/**
 * 将主键统一转换成字符串，便于 Set/Map 比较
 * @param value 原始主键
 * @returns 字符串主键
 */
export function toKey(value: unknown): string {
  return value === null || value === undefined ? '' : String(value)
}

/**
 * 判断一个值是否可以作为有效主键
 * @param value 原始值
 * @returns 是否有效
 */
export function isAvailableKey(value: unknown): value is BusinessKey {
  return value !== null && value !== undefined && value !== ''
}

/**
 * 深度优先遍历树
 * @param nodes 树节点数组
 * @param childrenKey 子节点字段名
 * @param callback 遍历回调
 * @param parent 父节点
 * @param level 层级，从 0 开始
 */
export function walkTree<T extends BusinessRecord>(
  nodes: T[],
  childrenKey: string,
  callback: (node: T, parent: T | null, level: number) => void,
  parent: T | null = null,
  level = 0
): void {
  nodes.forEach((node) => {
    callback(node, parent, level)
    const children = node[childrenKey]
    if (Array.isArray(children) && children.length > 0) {
      walkTree(children as T[], childrenKey, callback, node, level + 1)
    }
  })
}

/**
 * 在树中查找第一个符合条件的节点
 * @param nodes 树节点数组
 * @param childrenKey 子节点字段名
 * @param predicate 判断函数
 * @returns 找到的节点或 undefined
 */
export function findTreeNode<T extends BusinessRecord>(
  nodes: T[],
  childrenKey: string,
  predicate: (node: T) => boolean
): T | undefined {
  for (const node of nodes) {
    if (predicate(node)) {
      return node
    }
    const children = node[childrenKey]
    if (Array.isArray(children) && children.length > 0) {
      const find = findTreeNode(children as T[], childrenKey, predicate)
      if (find) {
        return find
      }
    }
  }
  return undefined
}

/**
 * 收集树中所有节点的主键
 * @param nodes 树节点数组
 * @param keyKey 主键字段名
 * @param childrenKey 子节点字段名
 * @returns 主键数组
 */
export function collectTreeKeys<T extends BusinessRecord>(
  nodes: T[],
  keyKey: string,
  childrenKey: string
): BusinessKey[] {
  const keys: BusinessKey[] = []
  walkTree(nodes, childrenKey, (node) => {
    if (isAvailableKey(node[keyKey])) {
      keys.push(node[keyKey])
    }
  })
  return keys
}

/**
 * 比较两个主键数组是否一致（忽略顺序）
 * @param a 主键数组一
 * @param b 主键数组二
 * @returns 是否一致
 */
export function isSameKeyList(a: Array<BusinessKey | undefined>, b: Array<BusinessKey | undefined>): boolean {
  const left = a.filter(isAvailableKey).map(toKey).sort()
  const right = b.filter(isAvailableKey).map(toKey).sort()
  return left.length === right.length && left.every((key, index) => key === right[index])
}

/**
 * 将数值或字符串统一转换为可展示文本
 * @param value 原始值
 * @param fallback 空值兜底
 * @returns 展示文本
 */
export function toDisplayText(value: unknown, fallback = '-'): string {
  if (value === null || value === undefined || value === '') {
    return fallback
  }
  return String(value)
}
