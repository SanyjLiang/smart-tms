package com.zeroone.star.bizoffice.controller.enterprise.businesssetting;

import com.zeroone.star.bizoffice.annotation.OperateLog;
import com.zeroone.star.bizoffice.service.enterprise.businesssetting.IBusinessSettingService;
import com.zeroone.star.project.dto.j4.bizoffice.enterprise.businesssetting.BusinessSettingUpdateDTO;
import com.zeroone.star.project.j4.bizoffice.enterprise.businesssetting.BusinessSettingApis;
import com.zeroone.star.project.query.j4.bizoffice.enterprise.businesssetting.BusinessSettingQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.businesssetting.BusinessSettingVO;
import com.zeroone.star.project.vo.j4.bizoffice.enterprise.businesssetting.BusinessSettingResponseVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.media.Content;
import io.swagger.v3.oas.annotations.media.ExampleObject;
import io.swagger.v3.oas.annotations.media.Schema;
import io.swagger.v3.oas.annotations.responses.ApiResponse;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 描述：业务设置控制器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author Peobot
 * @version 1.0.0
 */
@RestController
@RequestMapping("/enterprise/businesssetting")
@Tag(name = "业务设置", description = "业务设置查询与保存接口")
public class BusinessSettingController implements BusinessSettingApis {

    @Resource
    private IBusinessSettingService businessSettingService;

    /**
     * 获取业务设置
     * @param query 查询条件（企业ID + 业务设置key），由 Spring 从查询参数绑定并校验
     * @return 指定业务设置，未配置时数据为空
     */
    @Override
    @GetMapping("/query-by-key")
    @Operation(summary = "获取业务设置",
            description = "按企业ID和key查询：contract_message_receiver为合同到期提醒人，"
                    + "receive_order_message_receiver为应收账款提醒人。settingValue为员工ID字符串，"
                    + "多个ID用英文逗号分隔，如6,7；空字符串表示未选择提醒人。"
                    + "未配置时返回成功响应且data:null；已配置时data为设置对象。")
    @ApiResponse(responseCode = "200", description = "查询成功，固定包含code、message和可为null的data",
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = BusinessSettingResponseVO.class),
                    examples = {
                            @ExampleObject(name = "已配置", value = """
                                    {"code":10000,"message":"操作成功","data":{"businessSettingId":3,"enterpriseId":2,
                                    "settingName":"合同到期提醒人","settingKey":"contract_message_receiver","settingValue":"6,7"}}
                                    """),
                            @ExampleObject(name = "未配置", value = """
                                    {"code":10000,"message":"操作成功","data":null}
                                    """)
                    }))
    public JsonVO<BusinessSettingVO> queryBusinessSetting(@Validated BusinessSettingQuery query) {
        return new BusinessSettingResponseVO(businessSettingService.getBusinessSetting(query));
    }

    /**
     * 保存业务设置
     * @param dto 业务设置数据
     * @return 保存结果
     */
    @Override
    @OperateLog(module = "业务设置", content = "保存业务设置")
    @PutMapping("/modify-setting")
    @Operation(summary = "保存业务设置",
            description = "按企业ID + 业务设置key保存设置内容：不存在时新增，已存在时覆盖更新。"
                    + "contract_message_receiver为合同到期提醒人，receive_order_message_receiver为应收账款提醒人；"
                    + "settingValue为员工ID字符串，多个ID用英文逗号拼接，如6,7；传空字符串表示清空提醒人。")
    @io.swagger.v3.oas.annotations.parameters.RequestBody(
            description = "业务设置保存请求：settingValue 传 6,7 表示两名提醒人，传 \"\" 表示清空",
            required = true,
            content = @Content(mediaType = "application/json",
                    schema = @Schema(implementation = BusinessSettingUpdateDTO.class),
                    examples = {
                            @ExampleObject(name = "多选提醒人", value = """
                                    {"enterpriseId":2,"settingKey":"contract_message_receiver","settingValue":"6,7"}
                                    """),
                            @ExampleObject(name = "清空提醒人", value = """
                                    {"enterpriseId":2,"settingKey":"contract_message_receiver","settingValue":""}
                                    """)
                    }))
    public JsonVO<String> modifyBusinessSetting(
            @Validated @RequestBody BusinessSettingUpdateDTO dto) {
        return businessSettingService.saveBusinessSetting(dto)
                ? JsonVO.success("保存成功")
                : JsonVO.fail("保存失败");
    }
}
