/**
 * 请求上下文标记。
 *
 * 目前只有一个用途：探测接口候选路径时，把全局错误 toast 临时压掉。
 *
 * 背景：`handlers.ts` 里每个 4xx 都会弹一次 `Request failed with status: 404`。
 * 探测一个接口有 6~8 个候选路径，若不禁音，首页一次加载就会连弹好几条，
 * 真正的问题反而被刷掉。
 *
 * 用计数而不是布尔，是因为探测可能嵌套（一个 api 函数里先后调两次）。
 */
let silentDepth = 0

/** 当前请求是否处于「静默」上下文 */
export function isSilentRequest(): boolean {
  return silentDepth > 0
}

/** 在静默上下文里执行一次请求，结束后恢复原状态 */
export async function withSilentRequest<T>(run: () => Promise<T>): Promise<T> {
  silentDepth += 1
  try {
    return await run()
  }
  finally {
    silentDepth -= 1
  }
}
