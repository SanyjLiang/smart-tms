package com.zeroone.star.syslog.controller;

import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sl.ol.OperatorLogAddDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.j2.sl.ol.OperatorLogApis;
import com.zeroone.star.project.query.j2.sl.ol.OperatorLogQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j2.sl.ol.OperatorLogDetailVO;
import com.zeroone.star.project.vo.j2.sl.ol.OperatorLogVO;
import com.zeroone.star.syslog.service.IOperatorLogService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.enums.ParameterIn;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import jakarta.validation.Valid;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

/**
 * <p>
 * 描述：操作日志前端控制器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 * @author ZhangZikun6666
 * @version 1.0.0
 */
@RestController
@RequestMapping("operate-log")
@Tag(name = "操作日志")
@Validated
public class OperatorLogController implements OperatorLogApis {

    @Resource
    private IOperatorLogService operatorLogService;

    @GetMapping("query-list")
    @Operation(summary = "获取操作日志列表（条件+分页）")
    @Override
    public JsonVO<PageDTO<OperatorLogVO>> queryOperatorLogList(OperatorLogQuery query) {
        if (query != null && query.getStartDate() != null && query.getEndDate() != null
                && query.getStartDate().isAfter(query.getEndDate())) {
            return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), "开始日期不能晚于结束日期");
        }
        return JsonVO.success(operatorLogService.listOperatorLogs(query));
    }

    @GetMapping("query-detail")
    @Operation(summary = "获取操作日志详情")
    @Parameter(description = "操作日志主键ID", name = "operateLogId", in = ParameterIn.QUERY, example = "35085", required = true)
    @Override
    public JsonVO<OperatorLogDetailVO> queryOperatorLogDetail(
            Long operateLogId) {
        OperatorLogDetailVO detail = operatorLogService.getOperatorLogDetail(operateLogId);
        if (detail == null) {
            return JsonVO.fail("操作日志不存在");
        }
        return JsonVO.success(detail);
    }

    @PostMapping("add")
    @Operation(summary = "新增操作日志")
    @Override
    public JsonVO<Long> addOperatorLog(@RequestBody OperatorLogAddDTO addDTO) {
        Long operateLogId = operatorLogService.saveOperatorLog(addDTO);
        if (operateLogId == null) {
            return JsonVO.fail("新增操作日志失败");
        }
        return JsonVO.success(operateLogId);
    }
}
