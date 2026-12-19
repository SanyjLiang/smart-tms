import { flushPromises, mount } from '@vue/test-utils'
import { afterEach, expect, it, vi } from 'vitest'
import FileUpload from '@/components/file-upload/FileUpload.vue'
import type { FileItem } from '@/components/file-upload/type'

afterEach(() => vi.unstubAllGlobals())

it('preserves server IDs when uploading, restoring, previewing and removing attachments', async () => {
  const existing = { id: '001', name: 'existing.pdf', url: '/existing.pdf' }
  const uploaded = {
    id: 'file-abc',
    name: 'stored.pdf',
    url: '/stored.pdf',
    type: 'application/pdf'
  }
  const uploadFn = vi.fn(async () => uploaded)
  const wrapper = mount(FileUpload, {
    props: { uploadFn, listType: 'text', modelValue: [existing] }
  })
  const input = wrapper.get('input[type=file]')
  Object.defineProperty(input.element, 'files', {
    value: [new File(['content'], 'local.pdf', { type: 'application/pdf' })]
  })
  await input.trigger('change')
  await flushPromises()

  expect(uploadFn).toHaveBeenCalledTimes(1)
  expect(wrapper.emitted('success')).toEqual([[uploaded]])
  const saved = wrapper.emitted<[FileItem[]]>('update:modelValue')?.slice(-1)[0]?.[0] ?? []
  expect(saved.map((file) => file.id)).toEqual(['001', 'file-abc'])
  wrapper.unmount()

  const reopened = mount(FileUpload, { props: { uploadFn, modelValue: saved } })
  await flushPromises()
  await reopened.findAll('.el-upload-list__item-preview')[1]!.trigger('click')
  expect(reopened.emitted('preview')).toEqual([[expect.objectContaining(uploaded)]])
  await reopened.findAll('.el-upload-list__item-delete')[1]!.trigger('click')
  expect(reopened.emitted('remove')).toEqual([[expect.objectContaining(uploaded)]])
  expect(reopened.emitted('update:modelValue')).toEqual([[[expect.objectContaining(existing)]]])
  reopened.unmount()
})

it('keeps queued image previews out of the business model during parallel uploads', async () => {
  vi.stubGlobal(
    'URL',
    class extends URL {
      static createObjectURL(file: File) {
        return `blob:${file.name}`
      }
      static revokeObjectURL() {}
    }
  )

  const first = { id: 'photo-1', name: 'first.png', url: '/first.png' }
  const second = { id: 'photo-2', name: 'second.png', url: '/second.png' }
  let finishSecond!: (item: FileItem) => void
  const pending = new Promise<FileItem>((resolve) => {
    finishSecond = resolve
  })
  const uploadFn = vi.fn((file: File) =>
    file.name === first.name ? Promise.resolve(first) : pending
  )
  const wrapper = mount(FileUpload, { props: { uploadFn, multiple: true } })
  const input = wrapper.get('input[type=file]')
  Object.defineProperty(input.element, 'files', {
    value: [new File(['1'], first.name), new File(['2'], second.name)]
  })
  await input.trigger('change')
  await flushPromises()

  const saved = wrapper.emitted<[FileItem[]]>('update:modelValue')?.slice(-1)[0]?.[0] ?? []
  expect(saved.map((file) => file.id)).toEqual(['photo-1'])
  await wrapper.setProps({ modelValue: saved })
  expect(wrapper.findAll('.el-upload-list__item')).toHaveLength(2)

  finishSecond(second)
  await flushPromises()
  const completed = wrapper.emitted<[FileItem[]]>('update:modelValue')?.slice(-1)[0]?.[0] ?? []
  expect(completed.map((file) => file.id)).toEqual(['photo-1', 'photo-2'])
  wrapper.unmount()
})
