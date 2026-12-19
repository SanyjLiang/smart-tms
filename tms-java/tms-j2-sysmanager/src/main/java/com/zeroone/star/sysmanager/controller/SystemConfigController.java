package com.zeroone.star.sysmanager.controller;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sm.sc.SystemConfigAddDTO;
import com.zeroone.star.project.dto.j2.sm.sc.SystemConfigUpdateDTO;
import com.zeroone.star.project.j2.sm.sc.SystemConfigApis;
import com.zeroone.star.project.query.j2.sm.sc.SystemConfigQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j2.sm.sc.SystemConfigVO;
import com.zeroone.star.sysmanager.service.ISystemConfigService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.tags.Tag;
import lombok.RequiredArgsConstructor;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.DeleteMapping;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.PutMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 描述：系统参数控制器（实现 tms-apis 中的 SystemConfigApis，5 个接口）
 * </p>
 */
@RestController
@RequestMapping("/system-config")
@Tag(name = "系统参数", description = "系统设置-系统参数")
@Validated
@RequiredArgsConstructor // 自动生成包含所有 final 字段的构造函数，Spring 用它注入
public class SystemConfigController implements SystemConfigApis {

    private final ISystemConfigService systemConfigService;

    @Operation(summary = "获取系统参数列表（条件+分页）", description = "按参数名称、参数键筛选，返回完整数据，可用于修改弹窗回填")
    @GetMapping("/page")
    @Override
    public JsonVO<PageDTO<SystemConfigVO>> querySystemConfigPage(SystemConfigQuery query) {
        return JsonVO.success(systemConfigService.querySystemConfigPage(query));
    }

    @Operation(summary = "获取指定系统参数", description = "按键取值，供系统中其他地方读取固定参数")
    @GetMapping("/{configKey}")
    @Override
    public JsonVO<SystemConfigVO> querySystemConfigByKey(
            @Parameter(description = "参数键，全局唯一", example = "super_password", required = true)
            @PathVariable("configKey") String configKey) {
        // 查不到时 service 返回 null，JsonVO.success(null) 的 data 就是空（项目配置了 non_null，键会消失）
        return JsonVO.success(systemConfigService.querySystemConfigByKey(configKey));
    }

    @Operation(summary = "新增系统参数")
    @PostMapping
    @Override
    public JsonVO<Long> addSystemConfig(
            @Parameter(description = "新增数据对象", required = true)
            @RequestBody SystemConfigAddDTO addDTO) {
        Long rows = systemConfigService.addSystemConfig(addDTO);
        if (rows == null || rows <= 0) {
            // 参数键重复：业务可预期失败，用返回码告诉前端，不抛异常
            return JsonVO.fail("参数键已存在，请更换");
        }
        return JsonVO.success(rows);
    }

    @Operation(summary = "修改系统参数", description = "参数键是唯一标识，编辑时不可修改")
    @PutMapping
    @Override
    public JsonVO<Long> modifySystemConfig(
            @Parameter(description = "修改数据对象", required = true)
            @RequestBody SystemConfigUpdateDTO updateDTO) {
        Long rows = systemConfigService.modifySystemConfig(updateDTO);
        if (rows == null || rows <= 0) {
            return JsonVO.fail("系统参数不存在，可能已被删除");
        }
        return JsonVO.success(rows);
    }

    @Operation(summary = "删除系统参数")
    @DeleteMapping("/{systemConfigId}")
    @Override
    public JsonVO<Long> removeSystemConfig(
            @Parameter(description = "系统参数ID", example = "1", required = true)
            @PathVariable("systemConfigId") Long systemConfigId) {
        Long rows = systemConfigService.removeSystemConfig(systemConfigId);
        if (rows == null || rows <= 0) {
            return JsonVO.fail("系统参数不存在，可能已被删除");
        }
        return JsonVO.success(rows);
    }
}
