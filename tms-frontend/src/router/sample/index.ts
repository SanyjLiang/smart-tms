const routes = [
  {
    path: '/sample',
    name: 'Sample',
    redirect: { path: '/sample/file' },
    component: () => import('@/views/sample/SampleView.vue'),
    children: [
      {
        name: 'slayout',
        path: '/sample/layout',
        component: () => import('@/views/sample/layout/Index.vue')
      },
      {
        name: 'sattachments',
        path: '/sample/attachments',
        component: () => import('@/views/sample/file-components/Attachments.vue')
      },
      {
        name: 'simportexport',
        path: '/sample/import-export',
        component: () => import('@/views/sample/file-components/ImportExport.vue')
      },
      {
        name: 'sdocumentcomponents',
        path: '/sample/document-components',
        component: () => import('@/views/sample/file-components/Document.vue')
      },
      {
        name: 'slistpage',
        path: '/sample/listpage',
        component: () => import('@/views/sample/listpage/Index.vue')
      },
      {
        name: 'sfile',
        path: '/sample/file',
        component: () => import('@/views/sample/file/FileUpload.vue')
      },
      {
        name: 'sexcel',
        path: '/sample/excel',
        component: () => import('@/views/sample/excel/Excel.vue')
      },
      {
        name: 'sprint',
        path: '/sample/print',
        component: () => import('@/views/sample/print/Print.vue')
      },
      {
        name: 'seditor',
        path: '/sample/editor',
        component: () => import('@/views/sample/editor/Editor.vue')
      },
      {
        name: 'spdf',
        path: '/sample/pdfobject',
        component: () => import('@/views/sample/pdfobject/PdfObject.vue')
      },
      {
        name: 'secharts',
        path: '/sample/echarts',
        component: () => import('@/views/sample/echarts/Echarts.vue')
      },
      {
        name: 'sformcreate',
        path: '/sample/formcreate',
        component: () => import('@/views/sample/formcreate/FormCreate.vue')
      },
      {
        name: 'sflow',
        path: '/sample/flow',
        component: () => import('@/views/sample/flow/Flow.vue')
      },
      {
        name: 'sflowm',
        path: '/sample/flowm',
        component: () => import('@/views/sample/flow/FlowManage.vue')
      },
      {
        name: 'smytable',
        path: '/sample/mytable',
        component: () => import('@/views/sample/mytable/Index.vue')
      },
      {
        name: 'smyform',
        path: '/sample/myform',
        component: () => import('@/views/sample/myform/Index.vue')
      },
      {
        name: 'sformcomponents',
        path: '/sample/form-components',
        component: () => import('@/views/sample/form-components/Index.vue')
      },
      {
        name: 'sordercreate',
        path: '/sample/order-create',
        component: () => import('@/views/sample/order-create/Index.vue')
      },
      {
        name: 'smysearch',
        path: '/sample/mysearch',
        component: () => import('@/views/sample/mysearch/Index.vue')
      },
      {
        name: 'smydialog',
        path: '/sample/mydialog',
        component: () => import('@/views/sample/mydialog/Index.vue')
      },
      {
        name: 'sofficeorg',
        path: '/sample/office/org',
        component: () => import('@/views/sample/office/OrgStructure.vue')
      },
      {
        name: 'sofficerole',
        path: '/sample/office/role',
        component: () => import('@/views/sample/office/RolePermission.vue')
      },
      {
        name: 'sofficenotice',
        path: '/sample/office/notice',
        component: () => import('@/views/sample/office/NoticeRecipient.vue')
      },
      {
        name: 'sofficeexpense',
        path: '/sample/office/expense',
        component: () => import('@/views/sample/office/ExpenseApproval.vue')
      },
      {
        name: 'smedicaltemplate',
        path: '/sample/medicaltemplate',
        component: () => import('@/views/sample/medical-template/MedicalTemplate.vue')
      },
      {
        name: 'smedicaltemplaterender',
        path: '/sample/medicaltemplaterender',
        component: () => import('@/views/sample/medical-template/MedicalTemplateRender.vue')
      },
      {
        name: 'samap',
        path: '/sample/amap',
        component: () => import('@/views/sample/amap/Index.vue')
      },
      {
        name: 'sdetail',
        path: '/sample/detail',
        component: () => import('@/views/sample/detail/index.vue')
      },
      {
        name: 'senterpriseDetail',
        path: '/sample/enterprise-detail',
        component: () => import('@/views/sample/detail/EnterpriseDetail.vue')
      }
    ]
  }
]

export default routes
