package com.zeroone.star.bizoffice;

import com.zeroone.star.bizoffice.controller.costapply.CostApplyController;
import com.zeroone.star.bizoffice.controller.enterprise.bank.BankController;
import com.zeroone.star.bizoffice.controller.enterprise.baseinfo.EnterpriseBaseInfoController;
import com.zeroone.star.bizoffice.controller.enterprise.businesssetting.BusinessSettingController;
import com.zeroone.star.bizoffice.controller.enterprise.flowconfig.FlowConfigController;
import com.zeroone.star.bizoffice.controller.enterprise.invoice.InvoiceController;
import com.zeroone.star.bizoffice.controller.flow.ApprovalActionController;
import com.zeroone.star.bizoffice.controller.flow.FlowController;
import com.zeroone.star.bizoffice.controller.notice.NoticeController;
import com.zeroone.star.bizoffice.controller.performance.EmployeeSalesTargetController;
import com.zeroone.star.bizoffice.controller.pic.PicController;
import com.zeroone.star.bizoffice.service.costapply.CostApplyService;
import com.zeroone.star.bizoffice.service.enterprise.EnterpriseAccessService;
import com.zeroone.star.bizoffice.service.enterprise.bank.IBankService;
import com.zeroone.star.bizoffice.service.enterprise.baseinfo.IEnterpriseBaseInfoService;
import com.zeroone.star.bizoffice.service.enterprise.businesssetting.IBusinessSettingService;
import com.zeroone.star.bizoffice.service.enterprise.flowconfig.IFlowConfigService;
import com.zeroone.star.bizoffice.service.enterprise.flowconfig.IFlowTaskService;
import com.zeroone.star.bizoffice.service.enterprise.invoice.IInvoiceService;
import com.zeroone.star.bizoffice.service.flow.ApprovalActionService;
import com.zeroone.star.bizoffice.service.flow.IFlowService;
import com.zeroone.star.bizoffice.service.notice.INoticeService;
import com.zeroone.star.bizoffice.service.performance.EmployeeSalesTargetService;
import com.zeroone.star.bizoffice.service.pic.IPicService;
import jakarta.annotation.Resource;
import org.junit.jupiter.api.Test;
import org.springframework.context.ApplicationContext;
import org.springframework.core.env.Environment;

import java.util.List;

import static org.junit.jupiter.api.Assertions.assertNotNull;

/**
 * <p>
 * 描述：业务办公服务上下文装配测试
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Jboss
 * @version 1.0.0
 */
class BizofficeApplicationTests extends AbstractBizofficeTest {

    @Resource
    Environment environment;

    @Resource
    ApplicationContext context;

    @Test
    void contextLoads() {
        System.out.println("active profiles = " + String.join(",", environment.getActiveProfiles()));
        System.out.println("datasource url = " + environment.getProperty("spring.datasource.url"));

        List<Class<?>> beans = List.of(
                // 控制器
                CostApplyController.class, BankController.class, EnterpriseBaseInfoController.class,
                BusinessSettingController.class, FlowConfigController.class, InvoiceController.class,
                ApprovalActionController.class, FlowController.class, NoticeController.class,
                EmployeeSalesTargetController.class, PicController.class,
                // 服务
                CostApplyService.class, IBankService.class, IEnterpriseBaseInfoService.class,
                IBusinessSettingService.class, IFlowConfigService.class, IFlowTaskService.class,
                IInvoiceService.class, IFlowService.class, ApprovalActionService.class,
                INoticeService.class, EmployeeSalesTargetService.class, IPicService.class,
                EnterpriseAccessService.class);
        beans.forEach(type -> assertNotNull(context.getBean(type), type.getSimpleName() + " 未装配"));
        System.out.println("装配完成的组件数 = " + beans.size());
    }
}
