export type RichTextMode = 'default' | 'simple'

export interface RichTextEditorProps {
  modelValue: string
  height?: string
  placeholder?: string
  disabled?: boolean
  mode?: RichTextMode
}
