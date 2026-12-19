package com.zeroone.star.syslog.controller;

import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.PageDTO;
import com.zeroone.star.project.dto.j2.sl.ll.LoginLogAddDTO;
import com.zeroone.star.project.enums.ResultStatus;
import com.zeroone.star.project.j2.sl.ll.LoginLoglApis;
import com.zeroone.star.project.query.j2.sl.ll.LoginLogQuery;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j2.sl.ll.LoginLogKeyDataVo;
import com.zeroone.star.project.vo.j2.sl.ll.LoginLogVo;
import com.zeroone.star.syslog.service.ILoginLogService;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.Parameter;
import io.swagger.v3.oas.annotations.enums.ParameterIn;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import org.springframework.validation.annotation.Validated;
import org.springframework.web.bind.annotation.*;

/**
 * <p>
 * 描述： 登录日志前端控制器
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author shouwang
 * @version 1.0.0
 */

@RestController
@RequestMapping("/login-log")
@Tag(name = "登录日志")
@Validated
public class LoginLogController implements LoginLoglApis {

    @Resource
    ILoginLogService loginLogService;

    @Resource
    UserHolder userHolder;

    @GetMapping("/query-data-list")
    @Operation(summary = "查询登录日志数据列表")
    @Override
    public JsonVO<PageDTO<LoginLogKeyDataVo>> queryLlDataList(@Validated LoginLogQuery query) {
        // 企业ID必须来自服务端可信上下文，不能由前端传
        UserDTO currentUser = userHolder.getCurrentUser();
        if(currentUser==null || currentUser.getEnterpriseId() == null){
            return JsonVO.create(null, ResultStatus.UNAUTHORIZED);
        }
        // 开始时间不能晚于结束时间
        if (query.getBeginTime() != null && query.getEndTime() != null
                && query.getBeginTime().isAfter(query.getEndTime())) {
            return JsonVO.create(null, ResultStatus.PARAMS_INVALID.getCode(), "开始时间不能晚于结束时间");
        }
        return JsonVO.success(loginLogService.LoginLogListAll(query, currentUser.getEnterpriseId()));
    }

    @GetMapping("/get-detail/{loginLogId}")
    @Operation(summary = "获取登录日志详情")
    @Parameter(name = "loginLogId", description = "登录日志ID",in= ParameterIn.PATH ,example = "132")
    @Override
    public JsonVO<LoginLogVo> getLlDetail(
            @PathVariable ("loginLogId") Long loginLogId) {
        UserDTO currentUser = userHolder.getCurrentUser();
        if(currentUser==null || currentUser.getEnterpriseId() == null){
            return JsonVO.create(null, ResultStatus.UNAUTHORIZED);
        }
        LoginLogVo vo = loginLogService.getLoginLogDetail(loginLogId, currentUser.getEnterpriseId());
        return vo == null ? JsonVO.fail("登录日志不存在") : JsonVO.success(vo);
    }


    @PostMapping("/inner/add-login-log")
    @Operation(summary = "添加登录日志（内部接口，供登录服务调用）")
    @Override
    public JsonVO<String> addLoginLog(@RequestBody @Validated LoginLogAddDTO dto) {
        if(loginLogService.addLoginLog(dto)){
            return JsonVO.success("添加成功");
        }
        return JsonVO.fail("添加登录日志失败");
    }
}
