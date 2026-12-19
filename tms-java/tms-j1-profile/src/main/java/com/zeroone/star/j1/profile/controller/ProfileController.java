package com.zeroone.star.j1.profile.controller;

import com.zeroone.star.project.exception.j1.BusinessException;
import com.zeroone.star.j1.profile.service.IProfileService;
import com.zeroone.star.project.components.user.UserDTO;
import com.zeroone.star.project.components.user.UserHolder;
import com.zeroone.star.project.dto.j1.profile.PasswordUpdateDTO;
import com.zeroone.star.project.dto.j1.profile.ProfileUpdateDTO;
import com.zeroone.star.project.j1.profile.ProfileApis;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j1.profile.ProfileVO;
import com.zeroone.star.project.vo.login.PermissionVO;
import io.swagger.v3.oas.annotations.Operation;
import io.swagger.v3.oas.annotations.tags.Tag;
import jakarta.annotation.Resource;
import jakarta.validation.Valid;
import org.springframework.web.bind.annotation.*;

import java.util.List;

/**
 * <p>
 * 个人中心 前端控制器
 * <p>
 * 五个接口的操作对象一律取自登录态（JWT 中的员工编号），
 * 不再额外接收 employeeId 参数，避免前端伪造编号越权操作他人账号。
 * </p>
 *
 * @author MYFeng66
 * @since 2026-11-12
 */
@RestController
@Tag(name = "个人中心", description = "权限刷新、个人信息查询/修改、换绑手机号、修改密码接口")
public class ProfileController implements ProfileApis {

    @Resource
    private IProfileService profileService;

    @Resource
    private UserHolder userHolder;

    @PutMapping("/refresh-perms")
    @Operation(summary = "刷新权限")
    @Override
    public JsonVO<List<PermissionVO>> refreshPermissions() {
        return JsonVO.success(profileService.refreshPermissions(currentEmployeeId()));
    }

    @GetMapping("/mine")
    @Operation(summary = "获取个人信息")
    @Override
    public JsonVO<ProfileVO> getProfile() {
        return JsonVO.success(profileService.getProfile(currentEmployeeId()));
    }

    @PutMapping("/mine")
    @Operation(summary = "修改个人信息")
    @Override
    public JsonVO<String> updateProfile(@Valid @RequestBody ProfileUpdateDTO profileUpdateDTO) {
        profileService.updateProfile(currentEmployeeId(), profileUpdateDTO);
        return JsonVO.success("个人信息修改成功");
    }

    @PostMapping("/mine/phone/code")
    @Operation(summary = "获取更换手机号验证码")
    @Override
    public JsonVO<String> getPhoneCode(@RequestParam("phone") String phone) {
        profileService.sendPhoneChangeCode(currentEmployeeId(), phone);
        return JsonVO.success("验证码已发送，5 分钟内有效");
    }

    @PutMapping("/mine/password")
    @Operation(summary = "修改密码")
    @Override
    public JsonVO<String> updatePassword(@Valid @RequestBody PasswordUpdateDTO passwordUpdateDTO) {
        profileService.updatePassword(currentEmployeeId(), passwordUpdateDTO);
        return JsonVO.success("密码修改成功，请使用新密码重新登录");
    }

    /**
     * 从登录态解析当前员工编号
     * <p>
     * UserHolder 会优先读取网关透传的 user 请求头，没有则解析 Authorization 中的 JWT。
     * </p>
     *
     * @return 员工编号
     */
    private Long currentEmployeeId() {
        UserDTO user = userHolder.getCurrentUser();
        if (user == null || !org.springframework.util.StringUtils.hasText(user.getId())) {
            throw new BusinessException("未获取到登录用户信息，请重新登录");
        }
        try {
            return Long.valueOf(user.getId());
        } catch (NumberFormatException e) {
            throw new BusinessException("登录用户信息异常，请重新登录");
        }
    }
}
