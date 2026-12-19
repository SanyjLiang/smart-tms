package com.zeroone.star.sysmanager.controller;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sm.em.EnterpriseAddDTO;
import com.zeroone.star.project.dto.j2.sm.em.EnterpriseStatusDTO;
import com.zeroone.star.project.dto.j2.sm.em.EnterpriseUpdateDTO;
import com.zeroone.star.project.j2.sm.em.EmApis;
import com.zeroone.star.project.query.j2.sm.em.EnterpriseQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j2.sm.em.EnterpriseDetailVO;
import com.zeroone.star.project.vo.j2.sm.em.EnterpriseListVO;
import com.zeroone.star.sysmanager.service.IEnterpriseService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import jakarta.validation.Valid;
import jakarta.validation.constraints.Positive;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.*;
/**
 * 企业管理控制器。
 */
@RestController
@RequestMapping("/enterprise")
@Tag(name = "企业管理" ,description = "系统设置-企业管理接口")
@Validated
public class EmController implements EmApis {
    @Resource
    private IEnterpriseService enterpriseService;


    @Override
    @GetMapping("/query-enterprise-page")
    @Operation(summary = "获取企业列表（条件+分页）",description = "支持企业名称、联系人、企业类型、状态条件查询，恒按未删除过滤，无数据返回空列表")
    //get请求默认没有请求体，分页兜底在service层做了
    public JsonVO<PageDTO<EnterpriseListVO>> queryEnterprisePage(EnterpriseQuery query) {
        return JsonVO.success(enterpriseService.queryEnterprisePage(query));
    }

    @Override
    @GetMapping("/query-enterprise-detail")
    @Operation(summary = "获取企业详情", description = "按企业ID查询未删除的企业")
    public JsonVO<EnterpriseDetailVO> queryEnterpriseDetail(@RequestParam @Positive(message = "企业id必须大于0") Long enterpriseId) {
        try{
            EnterpriseDetailVO enterpriseDetailVO = enterpriseService.queryEnterpriseDetail(enterpriseId);
            if(enterpriseDetailVO==null){
                return JsonVO.fail("企业不存在或已经删除！");
            }
            return JsonVO.success(enterpriseDetailVO);
        }catch (Exception e){
            return JsonVO.fail("查询企业详情失败"+e.getMessage());
        }
    }

    @Override
    @PostMapping("/add-enterprise")
    @Operation(summary = "新增企业", description = "企业名称与统一社会信用代码不可重复，access_key 由管理端录入")
    public JsonVO<Long> addEnterprise(@RequestBody @Valid EnterpriseAddDTO addDTO) {
        try{
            return JsonVO.success(enterpriseService.addEnterprise(addDTO));
        }catch(IllegalArgumentException e){
            // 查重、省市区不合法等业务校验失败
            return JsonVO.fail(e.getMessage());
        }catch(Exception e){
            return JsonVO.fail("新增企业失败，请稍后重试！");
        }
    }

    @Override
    @PutMapping("/{enterpriseId}")
    @Operation(
            summary = "修改企业",
            description = "按白名单修改提交的企业字段，启禁用和删除走独立接口"
    )
    public JsonVO<Boolean> modifyEnterprise(
            @PathVariable("enterpriseId")
            Long enterpriseId,
            @RequestBody EnterpriseUpdateDTO updateDTO
    ) {
        return enterpriseService.update(enterpriseId, updateDTO);
    }

    @Override
    @DeleteMapping("/{enterpriseId}")
    @Operation(
            summary = "删除企业",
            description = "仅对已禁用且无关联订单、运单、付款单及收款单的企业执行软删除"
    )
    public JsonVO<Boolean> removeEnterprise(
            @PathVariable("enterpriseId")
            Long enterpriseId
    ) {
        return enterpriseService.remove(enterpriseId);
    }

    @Override
    @PutMapping("/{enterpriseId}/status")
    @Operation(
            summary = "启用或禁用企业",
            description = "disabledFlag：0启用，1禁用；版本控制待迁移及接口约定确认"
    )
    public JsonVO<Boolean> modifyEnterpriseStatus(
            @PathVariable("enterpriseId")
            Long enterpriseId,
            @RequestBody EnterpriseStatusDTO statusDTO
    ) {
        return enterpriseService.updateStatus(enterpriseId, statusDTO.getDisabledFlag(), statusDTO.getVersion());
    }



}
