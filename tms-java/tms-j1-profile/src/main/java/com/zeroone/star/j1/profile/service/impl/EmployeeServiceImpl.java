package com.zeroone.star.j1.profile.service.impl;

import com.baomidou.mybatisplus.extension.service.impl.ServiceImpl;
import com.zeroone.star.j1.profile.entity.Employee;
import com.zeroone.star.j1.profile.mapper.EmployeeMapper;
import com.zeroone.star.j1.profile.service.IEmployeeService;
import org.springframework.stereotype.Service;

/**
 * <p>
 * 个人信息查询实现类
 * </p>
 *
 * @author MYFeng66
 * @since 2026-11-19
 */
@Service
public class EmployeeServiceImpl
        extends ServiceImpl<EmployeeMapper, Employee>
        implements IEmployeeService {
}
