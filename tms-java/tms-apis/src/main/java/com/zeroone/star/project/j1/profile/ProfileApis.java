package com.zeroone.star.project.j1.profile;

import com.zeroone.star.project.dto.j1.profile.PasswordUpdateDTO;
import com.zeroone.star.project.dto.j1.profile.ProfileUpdateDTO;
import com.zeroone.star.project.vo.JsonVO;
import com.zeroone.star.project.vo.j1.profile.ProfileVO;
import com.zeroone.star.project.vo.login.PermissionVO;

import java.util.List;

/**
 * 个人中心接口
 * <p>
 * 定义权限刷新、个人信息查询/修改、换绑手机号验证码、修改密码的统一接口契约
 * </p>
 * <p>版权：&copy;01星球</p>
 * <p>地址：01星球总部</p>
 *
 * @author j1-MYFeng66
 * @version 1.0.0
 */
public interface ProfileApis {

    /**
     * 刷新当前登录用户的权限
     * <br>后台调整授权后可调用本接口重新加载，无需退出重登
     *
     * @return 刷新后的权限列表，前端拿到后直接替换本地权限数据
     */
    JsonVO<List<PermissionVO>> refreshPermissions();

    /**
     * 查看当前登录人的个人信息
     * <br>已脱敏：不含登录密码及内部管理字段
     *
     * @return 个人资料
     */
    JsonVO<ProfileVO> getProfile();

    /**
     * 修改当前登录人的个人信息
     * <br>仅允许修改员工名称、性别、手机号、备注；更换手机号时必须携带验证码
     *
     * @param profileUpdateDTO 待修改内容
     * @return 修改结果
     */
    JsonVO<String> updateProfile(ProfileUpdateDTO profileUpdateDTO);

    /**
     * 获取更换手机号验证码
     * <br>验证码发送至新手机号，有效期5分钟，有效期未过前不可重复发送
     *
     * @param phone 新手机号码
     * @return 发送结果
     */
    JsonVO<String> getPhoneCode(String phone);

    /**
     * 修改当前登录人的密码
     * <br>需验证原密码，修改成功后需使用新密码重新登录
     *
     * @param passwordUpdateDTO 原密码 + 新密码 + 确认新密码
     * @return 修改结果
     */
    JsonVO<String> updatePassword(PasswordUpdateDTO passwordUpdateDTO);
}
