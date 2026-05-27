/*
 * iperf, Copyright (c) 2014, The Regents of the University of
 * California, through Lawrence Berkeley National Laboratory (subject
 * to receipt of any required approvals from the U.S. Dept. of
 * Energy).  All rights reserved.
 *
 * If you have questions about your rights to use or distribute this
 * software, please contact Berkeley Lab's Technology Transfer
 * Department at TTD@lbl.gov.
 *
 * NOTICE.  This software is owned by the U.S. Department of Energy.
 * As such, the U.S. Government has been granted for itself and others
 * acting on its behalf a paid-up, nonexclusive, irrevocable,
 * worldwide license in the Software to reproduce, prepare derivative
 * works, and perform publicly and display publicly.  Beginning five
 * (5) years after the date permission to assert copyright is obtained
 * from the U.S. Department of Energy, and subject to any subsequent
 * five (5) year renewals, the U.S. Government is granted for itself
 * and others acting on its behalf a paid-up, nonexclusive,
 * irrevocable, worldwide license in the Software to reproduce,
 * prepare derivative works, distribute copies to the public, perform
 * publicly and display publicly, and to permit others to do so.
 *
 * This code is distributed under a BSD style license, see the LICENSE
 * file for complete information.
 */
enum {
    UNIT_LEN = 32
};

double unit_atof( const char *s );
double unit_atof_rate( const char *s );
iperf_size_t unit_atoi( const char *s );
uint32_t xorshift32();
uint64_t unit_time_atoi( const char *s );
void unit_snprintf( char *s, int inLen, double inNum, char inFormat );
int calculate_uniform_delay(int gap_time, int gap_time_max);
uint32_t calculate_poisson_delay(uint32_t mu, uint32_t sigma);
int calculate_discrete_delay(int gap_time, int gap_time_max, struct val_prob *distribution, int len);
void custom_high_precision_sleep_us(uint64_t delay_us);
int get_size_distrib(int randint, int size, struct val_prob* pairs);


