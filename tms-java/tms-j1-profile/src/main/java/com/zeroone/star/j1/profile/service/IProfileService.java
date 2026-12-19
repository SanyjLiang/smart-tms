package com.zeroone.star.j1.profile.service;

import com.zeroone.star.project.dto.j1.profile.PasswordUpdateDTO;
import com.zeroone.star.project.dto.j1.profile.ProfileUpdateDTO;
import com.zeroone.star.project.vo.j1.profile.ProfileVO;
import com.zeroone.star.project.vo.login.PermissionVO;

import java.util.List;

/**
 * <p>
 * 描述：个人中心业务接口
 * <p>
 * 所有方法的 employeeId 均由控制层从登录态（JWT）解析后传入，
 * 不接受前端传入的员工编号，从根上避免越权修改他人资料。
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j1-MYFeng66
 * @version 1.0.0
 */
public interface IProfileService {

    /**
     * 刷新当前登录人的按钮权限
     *
     * @param employeeId 员工编号
     * @return 权限列表
     */
    List<PermissionVO> refreshPermissions(Long employeeId);

    /**
     * 查询当前登录人的个人资料
     *
     * @param employeeId 员工编号
     * @return 个人资料（不含密码等敏感字段）
     */
    ProfileVO getProfile(Long employeeId);

    /**
     * 修改当前登录人的个人资料
     *
     * @param employeeId 员工编号
     * @param dto        待修改内容，换绑手机号时必须携带验证码
     */
    void updateProfile(Long employeeId, ProfileUpdateDTO dto);

    /**
     * 向新手机号发送换绑验证码
     * <p>
     * 有效期 5 分钟、60 秒内不可重发，二者以常量形式固化在实现类中，
     * 接口契约（ProfileApis#getPhoneCode）返回的是提示文案，故此处不返回结构体。
     * </p>
     *
     * @param employeeId 员工编号
     * @param phone      新手机号
     */
    void sendPhoneChangeCode(Long employeeId, String phone);

    /**
     * 修改当前登录人的登录密码
     *
     * @param employeeId 员工编号
     * @param dto        原密码 + 新密码 + 确认密码
     */
    void updatePassword(Long employeeId, PasswordUpdateDTO dto);
}
